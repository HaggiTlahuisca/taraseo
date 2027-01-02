#pragma once

// Unified logger for TaraseoApp.exe that appends to the same taraseo.log used by
// taraseo.dll (UTF-16 LE with BOM, atomic FILE_APPEND_DATA) so Home > Diagnostics
// and the log file show a complete timeline of everything Taraseo does.

#include <filesystem>
#include <string>

namespace applog {

std::filesystem::path resolvePath();
void setPreferredPath(const std::filesystem::path &path);

void info(const std::string &message);
void warning(const std::string &message);
void error(const std::string &message);

// Incidente (Etapa 6): un problema que el usuario puede entender o reportar. Se escribe como
// "[incidente] accion=...; motivo=..." con nivel warning (isError false) o error.
void incident(bool isError, const std::string &action, const std::string &reason);

// Excepción no controlada en TaraseoApp.exe: registra el código y el módulo como incidente
// antes de que Windows termine el proceso. No captura 0xc0000409 (fallo rápido de Windows,
// que no pasa por este filtro); ese cierre se detecta por el marcador de sesión.
void installCrashHandler();

// Minivolcado local opcional (solo con consentimiento explícito del usuario).
// Cuando está activo, onUnhandledException guarda un archivo .dmp local en %APPDATA%\Taraseo.
void setMinidumpEnabled(bool enabled);
bool minidumpEnabled();

// Sesión en curso: un marcador en %APPDATA%\Taraseo\sesion-en-curso.txt que existe mientras
// la app corre. sessionBegin() reporta si la sesión anterior no llegó a sessionEnd() y la
// última acción que se registró entonces.
struct PreviousSession
{
    bool abnormal = false;
    std::string lastAction;
};
PreviousSession sessionBegin();
void sessionEnd();

} // namespace applog
