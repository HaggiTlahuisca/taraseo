// SPDX-FileCopyrightText: 2026 Haggi Tlahuisca
// SPDX-License-Identifier: AGPL-3.0-only
// Additional terms apply under Section 7; see ADDITIONAL_TERMS.md.

#pragma once

// Envoltorio ligero para rasterizar SVG con ThorVG (licencia MIT, librería estática CPU+SVG).
// Usa un puente C (__cdecl) para compatibilidad ABI con Win32 (/Gz StdCall) y x64/ARM64.

#include <cstdint>
#include <cstring>

extern "C"
{
	bool __cdecl tvg_svg_render_memory(const char *data, int size, int req_w, int req_h, uint32_t **out_pixels, int *out_w, int *out_h);
	bool __cdecl tvg_svg_render_file(const char *filename, int req_w, int req_h, uint32_t **out_pixels, int *out_w, int *out_h);
	void __cdecl tvg_svg_free(uint32_t *pixels);
}

namespace Taraseo
{
	namespace Shell
	{
		struct ThorSVG
		{
			ThorSVG() = default;

			ThorSVG(const char *data, int size, int width, int height)
			{
				load_from_memory(data, size, width, height);
			}

			ThorSVG(const char *filename, int width, int height)
			{
				load_from_file(filename, width, height);
			}

			~ThorSVG() { destroy(); }

			ThorSVG(const ThorSVG &) = delete;
			ThorSVG &operator=(const ThorSVG &) = delete;

			explicit operator bool() const { return pixels != nullptr && w > 0 && h > 0; }

			int width() const { return w; }
			int height() const { return h; }
			uint8_t *data() { return reinterpret_cast<uint8_t *>(pixels); }
			int stride() const { return w * 4; }

			ThorSVG &destroy()
			{
				if(pixels)
				{
					tvg_svg_free(pixels);
					pixels = nullptr;
				}
				w = h = 0;
				return *this;
			}

			ThorSVG &load_from_memory(const char *data, int size, int width = 0, int height = 0)
			{
				destroy();
				tvg_svg_render_memory(data, size, width, height, &pixels, &w, &h);
				return *this;
			}

			ThorSVG &load_from_file(const char *filename, int width = 0, int height = 0)
			{
				destroy();
				tvg_svg_render_file(filename, width, height, &pixels, &w, &h);
				return *this;
			}

			// Conversión a HBITMAP (ARGB premultiplicado de 32 bits, compatible con AlphaBlend).
			HBITMAP tobitmap(uint8_t **lpbits = nullptr) const
			{
				HBITMAP hbmp{};
				uint32_t *dst_bits = nullptr;
				if(pixels && w > 0 && h > 0)
				{
					BITMAPINFOHEADER bi = { sizeof(bi), w, -h, 1, 32 };
					hbmp = ::CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO *>(&bi), DIB_RGB_COLORS,
											  reinterpret_cast<void **>(&dst_bits), nullptr, 0);
					if(hbmp)
					{
						::memcpy(dst_bits, pixels, static_cast<size_t>(w) * static_cast<size_t>(h) * sizeof(uint32_t));
						if(lpbits) *lpbits = reinterpret_cast<uint8_t *>(dst_bits);
					}
				}
				return hbmp;
			}

			// Usa el canal alfa del SVG rasterizado y lo tiñe con el color indicado.
			HBITMAP tobitmap(Taraseo::Drawing::Color const &color) const
			{
				HBITMAP hbmp{};
				uint32_t *dst_bits{};
				if(pixels && w > 0 && h > 0)
				{
					BITMAPINFOHEADER bi = { sizeof(bi), w, -h, 1, 32 };
					hbmp = ::CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO *>(&bi), DIB_RGB_COLORS,
											  reinterpret_cast<void **>(&dst_bits), nullptr, 0);
					if(hbmp)
					{
						const long count = static_cast<long>(w) * static_cast<long>(h);
						for(long i = 0; i < count; i++)
						{
							const uint32_t a = pixels[i] >> 24;
							if(a == 0) continue;
							const uint32_t r = (color.r() * a) / 255;
							const uint32_t g = (color.g() * a) / 255;
							const uint32_t b = (color.b() * a) / 255;
							dst_bits[i] = (a << 24) | (b << 16) | (g << 8) | r;
						}
					}
				}
				return hbmp;
			}

		private:
			uint32_t *pixels{};
			int w{};
			int h{};
		};
	}
}
