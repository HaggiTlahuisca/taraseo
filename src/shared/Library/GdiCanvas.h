// SPDX-FileCopyrightText: 2026 Haggi Tlahuisca
// SPDX-License-Identifier: AGPL-3.0-only
// Additional terms apply under Section 7; see ADDITIONAL_TERMS.md.

#pragma once

// Lienzo de dibujo basado en GDI+ (incluido con Windows, sin dependencias de terceros).
// Sustituye al antiguo envoltorio de PlutoVG. No interpreta SVG.

#include <algorithm>
#include <vector>
#include <cstdint>

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

namespace Taraseo
{
	namespace Shell
	{
		// Inicia GDI+ una sola vez; no se cierra de forma explícita para evitar riesgos dentro de DllMain.
		inline bool GdiCanvasStartup()
		{
			static ULONG_PTR token = 0;
			static bool ok = []()
			{
				Gdiplus::GdiplusStartupInput input;
				return Gdiplus::GdiplusStartup(&token, &input, nullptr) == Gdiplus::Ok;
			}();
			return ok;
		}

		struct Gradient
		{
			struct Stop { double offset; uint32_t rgb; uint8_t a; };

			Gradient() {}
			Gradient(double x1, double y1, double x2, double y2) { create_linear(x1, y1, x2, y2); }
			Gradient(double cx, double cy, double cr, double fx, double fy, double fr) { create_radial(cx, cy, cr, fx, fy, fr); }

			Gradient &create_linear(double x1, double y1, double x2, double y2)
			{
				radial = false; valid = true; stops.clear();
				this->x1 = x1; this->y1 = y1; this->x2 = x2; this->y2 = y2;
				return *this;
			}
			Gradient &create_radial(double cx, double cy, double cr, double fx, double fy, double fr)
			{
				radial = true; valid = true; stops.clear();
				this->x1 = cx; this->y1 = cy; this->r = cr; this->x2 = fx; this->y2 = fy;
				(void)fr;
				return *this;
			}
			Gradient &add_stop(double offset, uint32_t rgb, uint8_t a = 255)
			{
				stops.push_back({ offset, rgb, a });
				return *this;
			}
			Gradient &add_stop(double offset, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
			{
				return add_stop(offset, (uint32_t(r) << 16) | (uint32_t(g) << 8) | b, a);
			}
			explicit operator bool() const { return valid; }

			bool radial{};
			bool valid{};
			double x1{}, y1{}, x2{}, y2{}, r{};
			std::vector<Stop> stops;
		};

		struct Canvas
		{
			Canvas() { GdiCanvasStartup(); }

			Canvas(int width, int height)
			{
				GdiCanvasStartup();
				create(width, height);
			}

			~Canvas() { destroy(); }
			Canvas(const Canvas &) = delete;
			Canvas &operator=(const Canvas &) = delete;

			explicit operator bool() const { return bitmap != nullptr; }

			int width() const { return w; }
			int height() const { return h; }
			uint8_t *data() { return pixels.data(); }
			int stride() const { return w * 4; }

			Canvas &destroy()
			{
				delete path; path = nullptr;
				delete g; g = nullptr;
				delete bitmap; bitmap = nullptr;
				pixels.clear();
				w = h = 0;
				return *this;
			}

			Canvas &create(int width, int height)
			{
				destroy();
				if(width <= 0 || height <= 0) return *this;
				w = width; h = height;
				pixels.assign(size_t(w) * size_t(h) * 4, 0);
				bitmap = new Gdiplus::Bitmap(w, h, w * 4, PixelFormat32bppPARGB, pixels.data());
				g = new Gdiplus::Graphics(bitmap);
				g->SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
				g->SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
				g->SetCompositingQuality(Gdiplus::CompositingQualityHighQuality);
				path = new Gdiplus::GraphicsPath(Gdiplus::FillModeWinding);
				return *this;
			}

			// --- Trazados ---
			Canvas &new_path() { if(path) path->Reset(); return *this; }

			Canvas &ellipse(double cx, double cy, double rx, double ry)
			{
				if(path) path->AddEllipse(Gdiplus::RectF((float)(cx - rx), (float)(cy - ry), (float)(rx * 2), (float)(ry * 2)));
				return *this;
			}
			Canvas &circle(double cx, double cy, double r) { return ellipse(cx, cy, r, r); }

			Canvas &rect(double x, double y, double w, double h, double r = 0.0) { return rect(x, y, w, h, r, r); }
			Canvas &rect(double x, double y, double w, double h, double rx, double ry)
			{
				if(!path) return *this;
				if(w <= 0 || h <= 0) return *this;
				if(rx < 0) rx = 0;
				if(ry < 0) ry = 0;
				if(rx > w / 2) rx = w / 2;
				if(ry > h / 2) ry = h / 2;
				if(rx <= 0 || ry <= 0)
				{
					path->AddRectangle(Gdiplus::RectF((float)x, (float)y, (float)w, (float)h));
					return *this;
				}
				float dx = (float)(rx * 2), dy = (float)(ry * 2);
				float fx = (float)x, fy = (float)y, fw = (float)w, fh = (float)h;
				path->StartFigure();
				path->AddArc(fx, fy, dx, dy, 180, 90);
				path->AddArc(fx + fw - dx, fy, dx, dy, 270, 90);
				path->AddArc(fx + fw - dx, fy + fh - dy, dx, dy, 0, 90);
				path->AddArc(fx, fy + fh - dy, dx, dy, 90, 90);
				path->CloseFigure();
				return *this;
			}

			// Polígono cerrado; xy = pares x,y; scale multiplica las coordenadas.
			Canvas &polygon(const double *xy, int count, double scale = 1.0)
			{
				if(!path || count < 3) return *this;
				std::vector<Gdiplus::PointF> pts;
				for(int i = 0; i < count; i++)
					pts.push_back(Gdiplus::PointF((float)(xy[i * 2] * scale), (float)(xy[i * 2 + 1] * scale)));
				path->StartFigure();
				path->AddPolygon(pts.data(), count);
				path->CloseFigure();
				return *this;
			}

			// --- Relleno y trazo ---
			Canvas &fill(bool preserve = false)
			{
				return fill(current_rgb, current_a, preserve);
			}
			Canvas &fill(uint32_t rgb, uint8_t a = 255, bool preserve = false)
			{
				current_rgb = rgb; current_a = a;
				if(g && path)
				{
					Gdiplus::SolidBrush brush(Gdiplus::Color(a, get_color_r(rgb), get_color_g(rgb), get_color_b(rgb)));
					g->FillPath(&brush, path);
				}
				if(!preserve) new_path();
				return *this;
			}
			Canvas &fill(uint8_t r, uint8_t g_, uint8_t b, uint8_t a = 255, bool preserve = false)
			{
				return fill((uint32_t(r) << 16) | (uint32_t(g_) << 8) | b, a, preserve);
			}
			Canvas &fill(const Gradient &gr, bool preserve = false)
			{
				if(g && path && gr.valid && !gr.stops.empty())
				{
					auto stops = gr.stops;
					std::stable_sort(stops.begin(), stops.end(), [](auto &a, auto &b) { return a.offset < b.offset; });
					auto col = [](const Gradient::Stop &s) { return Gdiplus::Color(s.a, get_color_r(s.rgb), get_color_g(s.rgb), get_color_b(s.rgb)); };

					if(!gr.radial)
					{
						if(gr.x1 != gr.x2 || gr.y1 != gr.y2)
						{
							Gdiplus::LinearGradientBrush brush(Gdiplus::PointF((float)gr.x1, (float)gr.y1),
															   Gdiplus::PointF((float)gr.x2, (float)gr.y2),
															   col(stops.front()), col(stops.back()));
							std::vector<Gdiplus::Color> colors;
							std::vector<Gdiplus::REAL> pos;
							if(stops.front().offset > 0) { colors.push_back(col(stops.front())); pos.push_back(0); }
							for(auto &s : stops)
							{
								colors.push_back(col(s));
								pos.push_back((Gdiplus::REAL)std::clamp(s.offset, 0.0, 1.0));
							}
							if(stops.back().offset < 1) { colors.push_back(col(stops.back())); pos.push_back(1); }
							brush.SetInterpolationColors(colors.data(), pos.data(), (INT)colors.size());
							brush.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
							g->FillPath(&brush, path);
						}
					}
					else if(gr.r > 0)
	 				{
						// Relleno del exterior con el último color (equivale a "pad") y luego el círculo degradado.
						{
							Gdiplus::SolidBrush outer(col(stops.back()));
							g->FillPath(&outer, path);
						}
						Gdiplus::GraphicsPath circle;
						circle.AddEllipse(Gdiplus::RectF((float)(gr.x1 - gr.r), (float)(gr.y1 - gr.r), (float)(gr.r * 2), (float)(gr.r * 2)));
						Gdiplus::PathGradientBrush brush(&circle);
						brush.SetCenterPoint(Gdiplus::PointF((float)gr.x2, (float)gr.y2));
						// En GDI+ la posición 0 es el borde y 1 es el centro: se invierte.
						std::vector<Gdiplus::Color> colors;
						std::vector<Gdiplus::REAL> pos;
						if(stops.back().offset < 1) { colors.push_back(col(stops.back())); pos.push_back(0); }
						for(auto it = stops.rbegin(); it != stops.rend(); ++it)
						{
							colors.push_back(col(*it));
							pos.push_back((Gdiplus::REAL)(1.0 - std::clamp(it->offset, 0.0, 1.0)));
						}
						if(stops.front().offset > 0) { colors.push_back(col(stops.front())); pos.push_back(1); }
						brush.SetInterpolationColors(colors.data(), pos.data(), (INT)colors.size());
						Gdiplus::Region clip;
						g->GetClip(&clip);
						g->SetClip(path, Gdiplus::CombineModeIntersect);
						g->FillPath(&brush, &circle);
						g->SetClip(&clip);
					}
				}
				if(!preserve) new_path();
				return *this;
			}

			Canvas &stroke(bool preserve = false)
			{
				return stroke_fill(current_rgb, current_a, preserve);
			}
			Canvas &stroke_width(double width) { return line_width(width); }
			Canvas &line_width(double width) { pen_width = (float)width; return *this; }
			Canvas &stroke_fill(uint32_t rgb, uint8_t a = 255, bool preserve = false)
			{
				current_rgb = rgb; current_a = a;
				if(g && path)
				{
					Gdiplus::Pen pen(Gdiplus::Color(a, get_color_r(rgb), get_color_g(rgb), get_color_b(rgb)), pen_width);
					g->DrawPath(&pen, path);
				}
				if(!preserve) new_path();
				return *this;
			}

			// Borra (deja transparente) el área del trazado actual.
			Canvas &clear(bool preserve = false)
			{
				if(g && path)
				{
					auto old = g->GetCompositingMode();
					g->SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
					Gdiplus::SolidBrush brush(Gdiplus::Color(0, 0, 0, 0));
					g->FillPath(&brush, path);
					g->SetCompositingMode(old);
				}
				if(!preserve) new_path();
				return *this;
			}

			Canvas &save() { return *this; }
			Canvas &restore() { return *this; }

			// --- Conversión a HBITMAP (ARGB premultiplicado de 32 bits) ---
			HBITMAP tobitmap(uint8_t **lpbits = nullptr) const
			{
				HBITMAP hbmp{};
				uint32_t *dst_bits = nullptr;
				if(!pixels.empty())
				{
					BITMAPINFOHEADER bi = { sizeof(bi), w, -h, 1, 32 };
					hbmp = ::CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO *>(&bi), DIB_RGB_COLORS,
											  reinterpret_cast<void **>(&dst_bits), nullptr, 0);
					if(hbmp)
					{
						::memcpy(dst_bits, pixels.data(), pixels.size());
						if(lpbits) *lpbits = reinterpret_cast<uint8_t *>(dst_bits);
					}
				}
				return hbmp;
			}

			// Usa solo el canal alfa del dibujo y lo tiñe con el color indicado.
			HBITMAP tobitmap(Taraseo::Drawing::Color const &color) const
			{
				HBITMAP hbmp{};
				uint32_t *dst_bits{};
				if(!pixels.empty())
				{
					BITMAPINFOHEADER bi = { sizeof(bi), w, -h, 1, 32 };
					hbmp = ::CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO *>(&bi), DIB_RGB_COLORS,
											  reinterpret_cast<void **>(&dst_bits), nullptr, 0);
					if(hbmp)
					{
						auto p = reinterpret_cast<const uint32_t *>(pixels.data());
						for(long i = 0; i < w * h; i++)
						{
							uint32_t a = p[i] >> 24;
							if(a == 0) continue;
							uint32_t r = (color.r() * a) / 255;
							uint32_t gg = (color.g() * a) / 255;
							uint32_t b = (color.b() * a) / 255;
							dst_bits[i] = (a << 24) | (b << 16) | (gg << 8) | r;
						}
					}
				}
				return hbmp;
			}

			// Codifica la imagen a PNG con GDI+ (lo usa la captura de pantalla opcional).
			static uint8_t get_color(uint32_t rgba, int8_t index) { return uint8_t((rgba >> index) & 0xff); }
			static uint8_t get_color_r(uint32_t rgba) { return uint8_t((rgba >> 16) & 0xff); }
			static uint8_t get_color_g(uint32_t rgba) { return uint8_t((rgba >> 8) & 0xff); }
			static uint8_t get_color_b(uint32_t rgba) { return uint8_t(rgba & 0xff); }
			static uint8_t get_color_a(uint32_t rgba) { return uint8_t((rgba >> 24) & 0xff); }

		private:
			int w{}, h{};
			std::vector<uint8_t> pixels;
			Gdiplus::Bitmap *bitmap{};
			Gdiplus::Graphics *g{};
			Gdiplus::GraphicsPath *path{};
			float pen_width{ 1.0f };
			uint32_t current_rgb{};
			uint8_t current_a{ 255 };
		};
	}
}
