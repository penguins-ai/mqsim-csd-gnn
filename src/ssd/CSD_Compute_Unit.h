#ifndef CSD_COMPUTE_UNIT_H
#define CSD_COMPUTE_UNIT_H

#include <vector>
#include <cstdint>
#include "../sim/Sim_Defs.h"
#include "../host/Host_IO_Request.h"

namespace SSD_Components
{
    class User_Request;

    // Latency model constants — tune these to your target CSD hardware
    // Reservoir sampling over N elements at ~1ns/element is a reasonable starting point
    static constexpr sim_time_type CSD_BASE_LATENCY_NS    = 500;    // controller overhead
    static constexpr sim_time_type CSD_PER_ELEMENT_NS     = 1;      // per neighbour scanned

    class CSD_Compute_Unit
    {
    public:
        // Call this after the flash read for a CSD_SAMPLE request completes
        // Returns the simulated compute latency in nanoseconds
        static sim_time_type Execute_sampling(User_Request* user_request);

        // The actual reservoir sampling — returns k sampled indices
        // In simulation we don't have real data, so we just model the latency
        static std::vector<uint32_t> Reservoir_sample(uint32_t neighbour_count,
                                                       uint32_t k,
                                                       uint32_t seed);

        // Stats
        static uint64_t STAT_total_csd_requests;
        static uint64_t STAT_total_neighbours_scanned;
        static sim_time_type STAT_total_compute_time;
    };
}
#endif