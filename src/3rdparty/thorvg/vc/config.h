#pragma once

/* Static minimal configuration of ThorVG 1.1.4 for Taraseo (CPU + SVG only). */

#define THORVG_CPU_ENGINE_SUPPORT 1
#define THORVG_SVG_LOADER_SUPPORT 1
#define THORVG_FILE_IO_SUPPORT 1
#define THORVG_PARTIAL_RENDER_SUPPORT 1
#define THORVG_VERSION_STRING "1.1.4"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN 1
#endif
