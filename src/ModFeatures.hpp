#pragma once
#include <Geode/Geode.hpp>
#include <string>
#include <vector>

using namespace geode::prelude;

struct FeatureDef {
    std::string id;
    std::string name;
    std::string tab;
    bool defaultVal = false;
};

inline const std::vector<FeatureDef>& getAllFeatures() {
    static const std::vector<FeatureDef> features = {
        // --- Tab 1: Essential QOL (15) ---
        {"qol.startpos_switcher", "StartPos Switcher", "Essential QOL"},
        {"qol.smart_practice_sync", "Smart Practice Music Sync", "Essential QOL"},
        {"qol.confirm_exit_restart", "Confirm Exit / Restart", "Essential QOL"},
        {"qol.instant_restart", "Instant Restart Button", "Essential QOL"},
        {"qol.instant_practice", "Instant Practice Toggle", "Essential QOL"},
        {"qol.auto_checkpoint", "Auto-Checkpoint", "Essential QOL"},
        {"qol.checkpoint_undo", "Checkpoint Delete / Undo", "Essential QOL"},
        {"qol.auto_retry", "Auto-Retry on Death", "Essential QOL"},
        {"qol.clean_hud", "Hide Pause Button / Clean HUD", "Essential QOL"},
        {"qol.pause_stats", "Pause Menu Quick-Stats", "Essential QOL"},
        {"qol.progress_decimals", "Progress Bar Decimals", "Essential QOL"},
        {"qol.practice_audio_mix", "Practice Audio Volume Mix", "Essential QOL"},
        {"qol.no_respawn_flash", "No Respawn Blink / Flash", "Essential QOL"},
        {"qol.auto_save_progress", "Auto-Save Progress", "Essential QOL"},
        {"qol.quick_search_filters", "Quick Level Search Filters", "Essential QOL"},

        // --- Tab 2: Info Labels (10) ---
        {"hud.cps_counter", "Live CPS Counter", "Info Labels"},
        {"hud.fps_counter", "FPS & Frame Time (ms)", "Info Labels"},
        {"hud.attempt_info", "Attempt Counter & Timer", "Info Labels"},
        {"hud.noclip_accuracy", "Noclip Accuracy & Deaths", "Info Labels"},
        {"hud.jumps_and_clock", "Jump Counter & Clock Time", "Info Labels"},
        {"hud.player_coords", "Player X/Y & Speed", "Info Labels"},
        {"hud.best_run_overlay", "Best Run / Practice %", "Info Labels"},
        {"hud.custom_layout", "Custom Label Layout Mode", "Info Labels"},
        {"hud.keystroke_viz", "Touch / Keystroke Visualizer", "Info Labels"},
        {"hud.coin_tracker", "Coins & Level Info Widget", "Info Labels"},

        // --- Tab 3: Cheats & Bypasses (12) ---
        {"cheat.noclip", "Noclip", "Cheats & Bypasses"},
        {"cheat.speedhack", "Speedhack (Pitch Toggle)", "Cheats & Bypasses"},
        {"cheat.hitbox_viewer", "Hitbox Viewer", "Cheats & Bypasses"},
        {"cheat.hitbox_trail", "Hitbox Trail", "Cheats & Bypasses"},
        {"cheat.unlock_all_icons", "Universal Icon & Color Unlock", "Cheats & Bypasses"},
        {"cheat.text_limit_bypass", "Text Box Limit Bypass", "Cheats & Bypasses"},
        {"cheat.copy_hack", "Copy Hack", "Cheats & Bypasses"},
        {"cheat.no_mirror_shake", "No Mirror / Shake / Glow", "Cheats & Bypasses"},
        {"cheat.frame_stepper", "Frame Stepper", "Cheats & Bypasses"},
        {"cheat.macro_bot", "Basic Macro / Replay Bot", "Cheats & Bypasses"},
        {"cheat.safe_mode", "Safe Mode Indicator", "Cheats & Bypasses"},
        {"cheat.practice_coins", "Practice Coins / Lab Mode", "Cheats & Bypasses"},

        // --- Tab 4: Icon & Visuals (10) ---
        {"vis.rainbow_icons", "Rainbow Icon Cycler", "Icon & Visuals"},
        {"vis.pastel_icons", "Pastel Color Cycler", "Icon & Visuals"},
        {"vis.synced_gradient", "Synced Gradient Shift", "Icon & Visuals"},
        {"vis.wave_trail_tweak", "Custom Wave Trail Tweaks", "Icon & Visuals"},
        {"vis.ghost_trail", "Ghost Afterimage Trail", "Icon & Visuals"},
        {"vis.icon_scale_tweak", "Icon Scale & Tilt Tweak", "Icon & Visuals"},
        {"vis.death_effect_override", "Custom Death Effect", "Icon & Visuals"},
        {"vis.trail_fade_tweak", "Trail Fade & Opacity", "Icon & Visuals"},
        {"vis.menu_bg_tint", "Menu Background Tint", "Icon & Visuals"},
        {"vis.friend_badge", "Friend Squad Badge", "Icon & Visuals"},

        // --- Tab 5: Fun & Audio (8) ---
        {"fun.camera_chaos", "Gravity & Camera Chaos", "Fun & Audio"},
        {"fun.invisible_mode", "Invisible Player / Obstacles", "Fun & Audio"},
        {"fun.custom_click_sfx", "Custom Click / Release SFX", "Fun & Audio"},
        {"fun.custom_death_sfx", "Custom Death SFX", "Fun & Audio"},
        {"fun.crash_hitstop", "Crash Slow-Mo / Hitstop", "Fun & Audio"},
        {"fun.random_chaos", "Random Party Chaos", "Fun & Audio"},
        {"fun.soundboard_triggers", "Soundboard Quick Triggers", "Fun & Audio"},
        {"fun.celebration_burst", "Completion Particle Burst", "Fun & Audio"},

        // --- Tab 6: UI & Menu Engine (32) ---
        {"ui.theme_accent_cyan", "Theme Accent: Cyan", "UI & Menu Engine"},
        {"ui.theme_accent_pink", "Theme Accent: Neon Pink", "UI & Menu Engine"},
        {"ui.theme_accent_gold", "Theme Accent: Gold", "UI & Menu Engine"},
        {"ui.draggable_btn", "Draggable Floating Button", "UI & Menu Engine"},
        {"ui.compact_rows", "Compact Toggle Rows", "UI & Menu Engine"},
        {"ui.show_ids", "Show Feature IDs in Menu", "UI & Menu Engine"},
        {"ui.smooth_fade", "Smooth Menu Fade", "UI & Menu Engine"},
        {"ui.remember_tab", "Remember Last Open Tab", "UI & Menu Engine"},
        // Extra QOL & fun toggles (24) to reach 85+ features
        {"qol.no_level_complete_anim", "Fast Level Complete", "Essential QOL"},
        {"qol.skip_reward_popup", "Fast Chest / Reward Popup", "Essential QOL"},
        {"qol.show_attempt_startpos", "Show StartPos Index", "Essential QOL"},
        {"qol.practice_bugfix", "Practice Mode Physics Fix", "Essential QOL"},
        {"qol.auto_mute_bg", "Auto-Lower Music on Pause", "Essential QOL"},
        {"hud.session_time", "Session Playtime Label", "Info Labels"},
        {"hud.velocity_y", "Vertical Velocity (Y Vel)", "Info Labels"},
        {"hud.click_count", "Total Clicks Counter", "Info Labels"},
        {"hud.best_attempt_pct", "Current Best % Label", "Info Labels"},
        {"hud.fps_avg", "Average FPS Label", "Info Labels"},
        {"cheat.no_death_effect", "No Death Explosion", "Cheats & Bypasses"},
        {"cheat.no_orb_pulse", "No Orb Pulse", "Cheats & Bypasses"},
        {"cheat.no_portal_flash", "No Portal Flash", "Cheats & Bypasses"},
        {"cheat.force_practice_bar", "Always Show Practice Bar", "Cheats & Bypasses"},
        {"cheat.zero_delay_respawn", "Zero-Delay Respawn", "Cheats & Bypasses"},
        {"cheat.level_edit_unlock", "Allow Editing Any Level", "Cheats & Bypasses"},
        {"vis.solid_trail_color", "Solid Trail Color Lock", "Icon & Visuals"},
        {"vis.no_trail_pulse", "Disable Trail Pulse", "Icon & Visuals"},
        {"vis.wide_wave_trail", "Wide Wave Trail", "Icon & Visuals"},
        {"vis.dim_bg_in_game", "Dim Background in Level", "Icon & Visuals"},
        {"fun.flip_screen", "Flip Screen Horizontally", "Fun & Audio"},
        {"fun.upside_down_ui", "Upside-Down UI", "Fun & Audio"},
        {"fun.random_zoom_pulse", "Random Zoom Pulses", "Fun & Audio"},
        {"fun.drunk_tilt", "Gentle Camera Tilt", "Fun & Audio"},
    };
    return features;
}

inline bool isFeatureEnabled(const std::string& id) {
    return Mod::get()->getSavedValue<bool>(id, false);
}

inline void setFeatureEnabled(const std::string& id, bool value) {
    Mod::get()->setSavedValue<bool>(id, value);
}
