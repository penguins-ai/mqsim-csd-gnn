#ifndef CSD_PARAMS_MAP_H
#define CSD_PARAMS_MAP_H

#include <unordered_map>
#include <cstdint>
#include "Host_IO_Request.h"

namespace Host_Components
{
    extern std::unordered_map<uint16_t, CSD_Sample_Params*> csd_params_map;
}

#endif