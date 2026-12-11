// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <windows.h>

#include <cstdint>
#include <cstring>

#include "pattern.h"

namespace wash_clock {

struct Clock {
    const uint8_t* advance = nullptr;
    const uint8_t* economy_slot = nullptr;
    const uint8_t* session_slot = nullptr;

    explicit operator bool() const { return advance != nullptr; }
};

inline Clock Locate(bool ats) {
    // shortcut: the ABI is verified for these Steam x64 builds; check a new build in Ghidra before adding it.
    struct Build {
        DWORD stamp, image_size, checksum;
        unsigned caller, advance;
    };
    constexpr Build ets2{0x6af6fd2f, 0x39f8000, 0x334bc66, 0xfe8dc0, 0x4a6f50};
    constexpr Build american{0x6af70b52, 0x39dd000, 0x3335b86, 0xfe9940, 0x4a7c80};
    const Build& build = ats ? american : ets2;
    const auto text = pattern::GameText();
    if (!text.size) return {};
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(text.base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(text.base + dos->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != build.stamp || nt->OptionalHeader.SizeOfImage != build.image_size ||
        nt->OptionalHeader.CheckSum != build.checksum) return {};

    const auto* caller = text.base + build.caller;
    const auto* advance = text.base + build.advance;
    constexpr uint8_t args[]{0x45,0x33,0xc9,0x8b,0x96,0xb8,0x01,0x00,0x00,0x48,0x8b,0xcf,
                             0xc6,0x44,0x24,0x20,0x00,0x45,0x8d,0x41,0x06,0xe8};
    constexpr uint8_t prologue[]{0x55,0x56,0x57,0x41,0x56,0x48,0x83,0xec,0x38,0x48,0x8b,0xf1,0x44,0x8b,0xf2,
                                 0x48,0x8b,0x0d};
    if (caller < text.begin || caller + 33 > text.begin + text.size || advance < text.begin ||
        advance + 35 > text.begin + text.size ||
        std::memcmp(caller, "\x48\x8b\x3d", 3) != 0 ||
        std::memcmp(caller + 7, args, sizeof(args)) != 0 ||
        std::memcmp(advance + 8, prologue, sizeof(prologue)) != 0 ||
        pattern::Rel32(caller + 29, caller + 33) != advance) return {};
    const auto* economy = pattern::Rel32(caller + 3, caller + 7);
    const auto* session = pattern::Rel32(advance + 26, advance + 30);
    if (economy < text.base || economy + sizeof(void*) > text.base + build.image_size ||
        session < text.base || session + sizeof(void*) > text.base + build.image_size) return {};
    return {advance, economy, session};
}

inline bool Advance(const Clock& clock, uint32_t observed, uint32_t target) {
    __try {
        const auto* session = *reinterpret_cast<const uint8_t* const*>(clock.session_slot);
        if (session && session[0x0b] >= 6 && session[0x0b] <= 9) return false;
        const auto* economy = *reinterpret_cast<const uint8_t* const*>(clock.economy_slot);
        if (!economy) return false;
        const auto* time = reinterpret_cast<const uint32_t*>(economy + 0x19c);
        // game.time can be one natural tick behind this frame's native clock.
        const uint32_t current = *time;
        if (current < observed || current - observed > 1) return false;
        if (current >= target) return true;
        if (target - current > 60) return false;
        using AdvanceFn = void(__fastcall*)(const void*, uint32_t, unsigned, bool, bool);
        constexpr unsigned kLocalService = 6;  // the single-player cargo-service call's reason
        reinterpret_cast<AdvanceFn>(reinterpret_cast<uintptr_t>(clock.advance))(economy, target - current, kLocalService, false, false);
        return *time == target;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

}  // namespace wash_clock
