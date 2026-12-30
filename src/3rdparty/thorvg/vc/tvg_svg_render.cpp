// SPDX-FileCopyrightText: 2026 Haggi Tlahuisca
// SPDX-License-Identifier: AGPL-3.0-only
// Additional terms apply under Section 7; see ADDITIONAL_TERMS.md.

#include "thorvg.h"

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>

namespace
{
	bool ensure_tvg_init()
	{
		static std::once_flag flag;
		static bool initialized = false;
		std::call_once(flag, []()
		{
			// 0 threads: synchronous rasterization on the calling thread.
			// Avoids spawning background worker threads inside explorer.exe / shell DLL.
			initialized = (tvg::Initializer::init(0) == tvg::Result::Success);
		});
		return initialized;
	}

	bool render_picture(tvg::Picture *picture, int req_w, int req_h, uint32_t **out_pixels, int *out_w, int *out_h)
	{
		if(!picture || !out_pixels || !out_w || !out_h)
			return false;

		float pw = 0.0f;
		float ph = 0.0f;
		picture->size(&pw, &ph);

		int target_w = req_w;
		int target_h = req_h;

		if(target_w <= 0 && target_h <= 0)
		{
			target_w = (pw > 0.0f) ? static_cast<int>(std::ceil(pw)) : 0;
			target_h = (ph > 0.0f) ? static_cast<int>(std::ceil(ph)) : 0;
		}
		else if(target_w <= 0)
		{
			target_w = (pw > 0.0f && ph > 0.0f)
				? static_cast<int>(std::ceil((pw * static_cast<float>(target_h)) / ph))
				: target_h;
		}
		else if(target_h <= 0)
		{
			target_h = (pw > 0.0f && ph > 0.0f)
				? static_cast<int>(std::ceil((ph * static_cast<float>(target_w)) / pw))
				: target_w;
		}

		if(target_w <= 0 || target_h <= 0)
		{
			tvg::Paint::rel(picture);
			return false;
		}

		picture->size(static_cast<float>(target_w), static_cast<float>(target_h));

		// Center if aspect ratio leaves slack in one axis.
		float rw = 0.0f;
		float rh = 0.0f;
		picture->size(&rw, &rh);
		if(rw > 0.0f && rh > 0.0f)
		{
			const float dx = (static_cast<float>(target_w) - rw) * 0.5f;
			const float dy = (static_cast<float>(target_h) - rh) * 0.5f;
			if(dx > 0.01f || dy > 0.01f)
				picture->translate(dx, dy);
		}

		const size_t pixel_count = static_cast<size_t>(target_w) * static_cast<size_t>(target_h);
		auto *buffer = static_cast<uint32_t *>(std::calloc(pixel_count, sizeof(uint32_t)));
		if(!buffer)
		{
			tvg::Paint::rel(picture);
			return false;
		}

		auto *canvas = tvg::SwCanvas::gen();
		if(!canvas)
		{
			std::free(buffer);
			tvg::Paint::rel(picture);
			return false;
		}

		if(canvas->target(buffer, static_cast<uint32_t>(target_w),
						  static_cast<uint32_t>(target_w), static_cast<uint32_t>(target_h),
						  tvg::ColorSpace::ARGB8888) != tvg::Result::Success)
		{
			delete canvas;
			std::free(buffer);
			tvg::Paint::rel(picture);
			return false;
		}

		if(canvas->add(picture) != tvg::Result::Success)
		{
			delete canvas;
			std::free(buffer);
			tvg::Paint::rel(picture);
			return false;
		}

		// Ownership of picture now belongs to canvas.
		const bool ok = (canvas->draw(true) == tvg::Result::Success) &&
						(canvas->sync() == tvg::Result::Success);

		delete canvas;

		if(!ok)
		{
			std::free(buffer);
			return false;
		}

		*out_pixels = buffer;
		*out_w = target_w;
		*out_h = target_h;
		return true;
	}
}

extern "C"
{
	bool __cdecl tvg_svg_render_memory(const char *data, int size, int req_w, int req_h, uint32_t **out_pixels, int *out_w, int *out_h)
	{
		if(!data || size <= 0 || !ensure_tvg_init())
			return false;

		auto *picture = tvg::Picture::gen();
		if(!picture)
			return false;

		if(picture->load(data, static_cast<uint32_t>(size), "svg", nullptr, true) != tvg::Result::Success)
		{
			tvg::Paint::rel(picture);
			return false;
		}

		return render_picture(picture, req_w, req_h, out_pixels, out_w, out_h);
	}

	bool __cdecl tvg_svg_render_file(const char *filename, int req_w, int req_h, uint32_t **out_pixels, int *out_w, int *out_h)
	{
		if(!filename || !*filename || !ensure_tvg_init())
			return false;

		auto *picture = tvg::Picture::gen();
		if(!picture)
			return false;

		if(picture->load(filename) != tvg::Result::Success)
		{
			tvg::Paint::rel(picture);
			return false;
		}

		return render_picture(picture, req_w, req_h, out_pixels, out_w, out_h);
	}

	void __cdecl tvg_svg_free(uint32_t *pixels)
	{
		std::free(pixels);
	}
}
