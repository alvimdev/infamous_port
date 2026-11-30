// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
// iss (2026-11-29): live counts of the native recording objects that keep driver memory
// (command buffers and descriptor pools), printed with MEMORY_CENSUS. A 107 minute session (RX
// 6600, Windows) grew VRAM that neither VMA nor the arena holds from 0.9 to 2.6 GB, and 1-16 MB
// private allocations from 222 (2.4 GB) to 636 (8.4 GB), only while playing, with no new
// pipelines. Segments, recordings and their pools are recycled oldest first and their spares
// are never destroyed, so one entry the command processor never takes holds every newer one.
//
// ISS_NATIVE_TRIM=1 (off by default): spare descriptor pools beyond 4 per worker and spare
// native recorder recordings beyond 64 per worker are destroyed when reclaimed.
#include <atomic>
#include <cstdint>
#include <cstdlib>

namespace iss::native_census {
// Native passes (native_passes.cpp): segments waiting to retire, and retired ones kept to reuse.
inline std::atomic<std::int64_t> segments_live{0}, segments_spare{0};
inline std::atomic<std::uint64_t> segments_created{0};
// Native passes lanes (native_passes_rasterizer.inl): secondary command buffers allocated less
// freed.
inline std::atomic<std::int64_t> pass_secondaries{0};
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
