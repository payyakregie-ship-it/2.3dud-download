#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace loader23 {

// 2.3 Loader package manifest contract.
// Packages are data-only until a separately built, trusted Geode module is installed.
// The loader must never execute downloaded scripts or native code from an untrusted source.

enum class ModCategory : std::uint8_t {
    Editor, Gameplay, Utility, Developer
};

struct ModDescriptor {
    std::string_view id;
    std::string_view name;
    std::string_view summary;
    ModCategory category;
    std::string_view gdVersion;
    std::string_view packageVersion;
    std::string_view packageUrl;
    std::string_view sha256;
};

inline constexpr std::array<ModDescriptor, 9> kModCatalog{{
    {"icon-trigger", "Icon Trigger", "Place an icon-art trigger and configure icon, colors and glow.", ModCategory::Editor, "2.2081", "1.0.0", "", ""},
    {"ship-physics-21", "2.1 Ship Physics", "Toggle between the supported 2.1 and 2.2 ship-physics profiles.", ModCategory::Gameplay, "2.2081", "1.0.0", "", ""},
    {"frame-perfect-counter", "Frame Perfect Counter", "Record and inspect input timing with frame-window indicators.", ModCategory::Developer, "2.2081", "1.0.0", "", ""},
    {"collab-23", "Collab 2.3", "Tools for exchanging level sections and collaborating on layouts.", ModCategory::Editor, "2.2081", "1.0.0", "", ""},
    {"mods-box", "Mods Box", "A central dashboard for installed 2.3 Loader-compatible mods.", ModCategory::Utility, "2.2081", "1.0.0", "", ""},
    {"easy-3d", "Easy 3D", "Create depth and perspective effects for editor objects.", ModCategory::Editor, "2.2081", "1.0.0", "", ""},
    {"time", "Time", "Timeline and object-timing tools for level editing.", ModCategory::Editor, "2.2081", "1.0.0", "", ""},
    {"fake-mod", "Fake Mod", "Prototype mock mod panels and UI previews without changing gameplay.", ModCategory::Developer, "2.2081", "1.0.0", "", ""},
    {"add-mods", "Add Mods", "Import and validate compatible 2.3 Loader package manifests.", ModCategory::Utility, "2.2081", "1.0.0", "", ""}
}};

inline bool isCompatible(const ModDescriptor& mod, std::string_view gdVersion) {
    return mod.gdVersion == gdVersion;
}

} // namespace loader23
