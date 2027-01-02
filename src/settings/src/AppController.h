#pragma once

// Connects AppWindow (ui/app.slint) to taraseo.exe, the registry and shell.log.
// Every taraseo.exe call runs on the Worker; results come back on the UI thread.

#include "app.h"

#include "LogReader.h"
#include "PageHistory.h"
#include "ShellCli.h"
#include "Status.h"
#include "Worker.h"

#include <functional>
#include <optional>
#include <string>
#include <vector>
#include "WindowPoll.h"

struct AppOptions
{
    bool noOnboarding = false; // --no-onboarding (development)
    int startPage = 0;         // --page <name>  (development)
    int onboardingStep = -1;   // --onboarding <1|2|3>: show the dialog at that step (development)
    std::wstring statusFile;   // --status-json <file>: Home reads it instead of -status (development)
    std::string language;      // --lang <auto|en|zh-CN|...>: this run only, not saved (development)
    std::string shownLanguage; // --ui-lang <en|zh-CN|...>: from the update helper, see AppController.cpp
    std::wstring testPo;       // --po <file>: the translator preview with that .po file
};

class AppController
{
public:
    AppController(slint::ComponentHandle<AppWindow> ui, AppOptions options);
    ~AppController();

    // Call once the event loop runs and the native window exists.
    void attachWindow(HWND hwnd);
    void start();
    void saveWindowPlacement();
    // First launch without a saved placement: shrink a default window that does not fit
    // the monitor's work area (for example 820 px tall on a 1366x768 screen).
    void fitDefaultWindowPlacement();

    // A `-config:init` from Home or the first-run dialog went through: the active
    // root taraseo.nss changed. UI thread.
    void onConfigChanged(std::function<void()> fn) { configChanged_.push_back(std::move(fn)); }

private:
    struct Snapshot
    {
        std::optional<ShellStatus> status;
        std::string error;
        std::vector<LogEntry> log;
        std::string logPath;
    };

    void bindCallbacks();
    // Atrás y Adelante (PageHistory.h): la página cambió por un clic, un enlace o estos botones.
    void onPageChanged(int page);
    void stepHistory(bool backward);
    void stepHistoryNow(bool backward);
    bool hasUnsavedChanges() const;
    void saveCurrentSubstate();
    void restoreSubstate(const PageHistoryEntry &entry);
    void updateHistoryButtons();
    void refresh(bool quiet);
    void runAction(const std::string &id);
    // Preferences > Reset configuration: a snapshot in Backups, then `taraseo.exe -config:reset`.
    void resetConfig();
    // Preferences > Uninstall Taraseo: runs MSI uninstall directly or unregisters portable copy.
    void uninstallTaraseo();
    void applyTheme();
    void setTheme(int mode);
    // The Language setting: "" (Windows), "en" or a bundled code. Switches Slint's and the
    // C++ catalogs; nsp::onLanguageChanged callbacks push their text again.
    void applyLanguage(const std::string &setting, const std::string &shown = {});
    void setLanguage(int index);
    void pushLanguageOptions();
    // Writes or removes imports/settings-app-lang.nss so the right-click menu follows the
    // Language setting. Personal config only; on the Worker.
    void syncMenuLanguage();
    // The translator preview (Preferences > Language > Test a translation file, --po):
    // shows a .po file for this session, nothing saved. Stop goes back to the setting.
    void pickTestTranslation();
    bool loadTestTranslation(const std::wstring &file, bool reload);
    void stopTestTranslation();
    void setBusy(bool busy, const std::string &label = {});
    void showToast(const std::string &kind, const std::string &title, const std::string &text = {});
    void applySnapshot(Snapshot snap, bool quiet);
    void openPath(const std::string &path);
    // Home > Diagnostics: la lista sale de log_, filtrada por "solo incidentes" si está activo.
    void rebuildDiagnostics();
    // "Copiar resumen para reportar": texto sin nombre de usuario (rutas con %USERPROFILE%).
    void copySummary();
    void resetWindowPlacement();
    bool applyDefaultWindowPlacement(bool onlyIfTooLarge);

    Snapshot collect() const; // worker thread

    slint::ComponentHandle<AppWindow> ui_;
    AppOptions options_;
    ShellCli cli_;
    PageHistory history_; // las páginas visitadas en la sesión, para Atrás y Adelante
    bool pendingNavBackward_ = true;
    std::optional<ShellStatus> status_;
    HWND hwnd_ = nullptr;
    bool firstStatus_ = true;
    bool busy_ = false;
    bool lastDark_ = true;
    std::string languageSetting_; // "" follows Windows
    std::wstring testFile_;       // the translator preview's .po file, while it shows
    std::vector<LogEntry> log_;   // las últimas entradas leídas de taraseo.log (Home > Diagnostics)
    std::vector<std::function<void()>> configChanged_;
    slint::Timer toastTimer_;
    WindowPoll themePoll_;
    Worker worker_; // last: joined first, before cli_ goes away
};
