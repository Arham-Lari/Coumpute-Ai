
#include "NodeService.h"

bool NodeService::registerNode(
    const Node &node,
    std::string &error
) const
{
    // Validate hostname
    if (node.hostname.empty())
    {
        error = "Hostname is required";
        return false;
    }

    // Validate operating system
    if (node.operatingSystem.empty())
    {
        error = "Operating system is required";
        return false;
    }

    // Validate CPU cores
    if (node.cpuCores <= 0)
    {
        error = "Invalid CPU core count";
        return false;
    }

    // Validate RAM
    if (node.ramMb == 0)
    {
        error = "Invalid RAM size";
        return false;
    }

    return true;
}

