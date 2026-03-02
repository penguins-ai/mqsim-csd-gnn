#include "CSD_Compute_Unit.h"
#include "User_Request.h"
#include <random>
#include <numeric>

namespace SSD_Components
{
    uint64_t CSD_Compute_Unit::STAT_total_csd_requests = 0;
    uint64_t CSD_Compute_Unit::STAT_total_neighbours_scanned = 0;
    sim_time_type CSD_Compute_Unit::STAT_total_compute_time = 0;

    sim_time_type CSD_Compute_Unit::Execute_sampling(User_Request* req)
    {
        uint32_t n = req->CSD_params->neighbour_count;
        uint32_t k = req->CSD_params->k;
        uint32_t seed = req->CSD_params->seed;

        // Model: reservoir sampling is O(n)
        sim_time_type latency = CSD_BASE_LATENCY_NS + (sim_time_type)n * CSD_PER_ELEMENT_NS;

        // Run the actual algorithm (for functional correctness verification)
        auto sampled = Reservoir_sample(n, k, seed);

        // Update stats
        STAT_total_csd_requests++;
        STAT_total_neighbours_scanned += n;
        STAT_total_compute_time += latency;

        // Store result back into User_Request->Data for return to host
        // (In a real sim you'd DMA this back; here we just record it)
        req->Data = new std::vector<uint32_t>(std::move(sampled));

        return latency;
    }

    std::vector<uint32_t> CSD_Compute_Unit::Reservoir_sample(uint32_t n, uint32_t k, uint32_t seed)
    {
        std::mt19937 rng(seed);
        std::vector<uint32_t> reservoir(k);
        std::iota(reservoir.begin(), reservoir.end(), 0); // fill with 0..k-1
        for (uint32_t i = k; i < n; ++i) {
            std::uniform_int_distribution<uint32_t> dist(0, i);
            uint32_t j = dist(rng);
            if (j < k) reservoir[j] = i;
        }
        return reservoir;
    }
}