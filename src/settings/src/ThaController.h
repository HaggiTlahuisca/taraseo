#pragma once

#include "app.h"
#include "Worker.h"

#include <string>
#include <vector>

class ThaController
{
public:
    explicit ThaController(slint::ComponentHandle<AppWindow> ui);
    ~ThaController() = default;

private:
    struct TweakDef
    {
        std::string id;
        int category = 1;
        std::string categoryLabel;
        std::string title;
        std::string description;
        std::string tag1;
        std::string tag1Kind;
        std::string tag2;
        std::string tag2Kind;
        int risk = 0; // 0 Seguro, 1 Moderado, 2 Crítico
        bool isTool = false;
        bool interactive = false;
        bool needsAdmin = false;
        std::string applyLabel;
        std::string revertLabel;
        std::string applyScript;
        std::string revertScript;
        // Simple live-state check:
        //   "hkcu-dword", "hklm-dword", "hkcu-str", "svc-disabled", "svc-manual", "none"
        std::string checkKind;
        std::wstring checkPath;
        std::wstring checkName;
        std::wstring checkExpected;
    };

    void initTweaks();
    void refreshStates();
    void publish();
    void onApplyClicked(const std::string &id);
    void onRevertClicked(const std::string &id);
    void executeTweak(const TweakDef &def, bool revert, bool createRestorePoint);
    bool isApplied(const TweakDef &def) const;

    slint::ComponentHandle<AppWindow> ui_;
    Worker worker_;
    std::vector<TweakDef> tweaks_;
    std::vector<bool> applied_;
    int category_ = 0;
    std::string search_;
    bool busy_ = false;
    std::string pendingPromptId_;
};
