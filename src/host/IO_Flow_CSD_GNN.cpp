#include "IO_Flow_CSD_GNN.h"
#include "../sim/Engine.h"

/*Drives simulation from host side, generates the IO requests*/

namespace Host_Components
{
   
    IO_Flow_CSD_GNN::IO_Flow_CSD_GNN(
        const sim_object_id_type& name, uint16_t flow_id,
        LHA_type start_lsa_on_device, LHA_type end_lsa_on_device,
        uint16_t io_queue_id,
        uint16_t nvme_submission_queue_size, uint16_t nvme_completion_queue_size,
        IO_Flow_Priority_Class::Priority priority_class,
        sim_time_type stop_time,
        unsigned int total_requests_to_be_generated,
        uint32_t k, const std::vector<GraphNode>& graph_nodes,
        HostInterface_Types SSD_device_type,
        PCIe_Root_Complex* pcie_root_complex, SATA_HBA* sata_hba,
        bool enabled_logging, sim_time_type logging_period, std::string logging_file_path)
        : IO_Flow_Base(name, flow_id, start_lsa_on_device, end_lsa_on_device, io_queue_id,
                       nvme_submission_queue_size, nvme_completion_queue_size, priority_class,
                       stop_time, 0.0, total_requests_to_be_generated, SSD_device_type,
                       pcie_root_complex, sata_hba, enabled_logging, logging_period, logging_file_path),
          k(k), graph_nodes(graph_nodes), current_node_index(0), seed_counter(0)
    {}

    Host_IO_Request* IO_Flow_CSD_GNN::Generate_next_request()
    {
        if (current_node_index >= graph_nodes.size()) return nullptr;
        if (Simulator->Time() > stop_time) return nullptr;

        const GraphNode& node = graph_nodes[current_node_index++];

        auto* req = new Host_IO_Request();
        req->Arrival_time = Simulator->Time();
        req->Type = Host_IO_Request_Type::CSD_SAMPLE_IDS;
        req->Start_LBA = node.neighbour_list_lba;
        req->LBA_count = (node.neighbour_count * sizeof(uint64_t) + SECTOR_SIZE_IN_BYTE - 1) / SECTOR_SIZE_IN_BYTE;

        req->CSD_params = new CSD_Sample_Params();
        req->CSD_params->node_id = node.node_id;
        req->CSD_params->k = k;
        req->CSD_params->neighbour_count = node.neighbour_count;
        req->CSD_params->seed = seed_counter++;

        // Pick a command ID and stash params in the side-channel map
        // so Process_pcie_read_message can retrieve them after PCIe fetch
        //uint16_t command_id = *available_command_ids.begin();
        STAT_generated_request_count++;
        STAT_csd_sample_requests++;

        Submit_io_request(req);
        return req;
    }

    void IO_Flow_CSD_GNN::NVMe_consume_io_request(Completion_Queue_Entry* cqe)
    {
        // Base class handles request_queue_in_memory cleanup and response time stats
        IO_Flow_Base::NVMe_consume_io_request(cqe);
        IO_Flow_Base::NVMe_update_and_submit_completion_queue_tail();

        // Update our CSD-specific stats using the base class stats
        // which are already updated by the base class call above
        STAT_csd_sample_requests++;
    }
    void IO_Flow_CSD_GNN::Start_simulation()
    {
        IO_Flow_Base::Start_simulation();
        // Schedule first event at time 1 to kick off request generation
        Simulator->Register_sim_event(1, this, 0, 0);
    }
    void IO_Flow_CSD_GNN::Get_statistics(Utils::Workload_Statistics& stats,
        LPA_type(*Convert_host_logical_address_to_device_address)(LHA_type),
        page_status_type(*Find_NVM_subunit_access_bitmap)(LHA_type))
    {
        // Leave empty for now — populate if you need preconditioning statistics
    }

    void IO_Flow_CSD_GNN::Validate_simulation_config()
    {
        // nothing to validate for now
    }

    void IO_Flow_CSD_GNN::Execute_simulator_event(MQSimEngine::Sim_Event* event)
    {
        Host_IO_Request* req = Generate_next_request();
        if (req != nullptr) {
            // Schedule next request generation
            Simulator->Register_sim_event(Simulator->Time() + 1, this, 0, 0);
        }
    }
}