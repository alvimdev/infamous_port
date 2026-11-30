// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
// iss (2026-11-29): live counts of the native recorder's recordings (a secondary command buffer
// each) and of the native workers' descriptor pools, printed with MEMORY_CENSUS. Both are recycled
// oldest first and their spares are never destroyed, so their driver memory stays at the highest
// it has been. Native passes segments and lane command buffers have their own counts
// (ISS_NATIVE_PASSES_CMD_STATS=1, and the segment unblock of 2026-11-28).
//
// ISS_NATIVE_TRIM=1 (off by default): spare descriptor pools beyond 4 per worker (native recorder
// and native passes) and spare native recorder recordings beyond 64 per worker are destroyed when
// reclaimed.
#include <atomic>
#include <cstdint>
#include <cstdlib>

namespace iss::native_census {
// Native recorder (native_recorder.inl): recordings (one secondary command buffer each).
inline std::atomic<std::int64_t> recordings_live{0}, recordings_spare{0};
inline std::atomic<std::uint64_t> recordings_created{0}, recordings_trimmed{0};
// Descriptor pools of the native recorder and native passes workers, created less destroyed.
inline std::atomic<std::int64_t> worker_pools{0};
inline std::atomic<std::uint64_t> worker_pools_trimmed{0};

inline bool TrimEnabled() {
    static const bool on = [] {
        const char* p = std::getenv("ISS_NATIVE_TRIM");
        return p && p[0] == '1';
    }();
    return on;
}
constexpr std::size_t SparePools = 4;
constexpr std::size_t SpareRecordings = 64;
} // namespace iss::native_census
