#ifndef IO_FLOW_CSD_GNN_H
#define IO_FLOW_CSD_GNN_H

#include "IO_Flow_Base.h"
#include <vector>
#include <unordered_map>
#include <climits>

namespace Host_Components
{
    struct GraphNode {
        uint64_t node_id;
        LHA_type neighbour_list_lba;  // where this node's adjacency list lives on device
        uint32_t neighbour_count;
    };

    class IO_Flow_CSD_GNN : public IO_Flow_Base
    {
    public:
        IO_Flow_CSD_GNN(const sim_object_id_type& name, uint16_t flow_id,
                        LHA_type start_lsa_on_device, LHA_type end_lsa_on_device,
                        uint16_t io_queue_id,
                        uint16_t nvme_submission_queue_size,
                        uint16_t nvme_completion_queue_size,
                        IO_Flow_Priority_Class::Priority priority_class,
                        sim_time_type stop_time,
                        unsigned int total_requests_to_be_generated,
                        uint32_t k,
                        const std::vector<GraphNode>& graph_nodes,
                        HostInterface_Types SSD_device_type,
                        PCIe_Root_Complex* pcie_root_complex,
                        SATA_HBA* sata_hba,
                        bool enabled_logging,
                        sim_time_type logging_period,
                        std::string logging_file_path);

        Host_IO_Request* Generate_next_request() override;
        void NVMe_consume_io_request(Completion_Queue_Entry*) override;
        void Get_statistics(Utils::Workload_Statistics& stats,
                            LPA_type(*Convert_host_logical_address_to_device_address)(LHA_type),
                            page_status_type(*Find_NVM_subunit_access_bitmap)(LHA_type)) override;

        // Side-channel map for passing CSD_params across the PCIe boundary
        // Keyed on NVMe command identifier
        static std::unordered_map<uint16_t, CSD_Sample_Params*> csd_params_map;
        void Validate_simulation_config() override;
        void Execute_simulator_event(MQSimEngine::Sim_Event* event) override;
        void Start_simulation() override;

    private:
        uint32_t k;
        std::vector<GraphNode> graph_nodes;
        uint32_t current_node_index = 0;
        uint32_t seed_counter = 0;

        // Stats
        uint32_t STAT_csd_sample_requests = 0;
        sim_time_type STAT_sum_csd_response_time = 0;
        sim_time_type STAT_min_csd_response_time = ULLONG_MAX;
        sim_time_type STAT_max_csd_response_time = 0;
    };
}

#endif