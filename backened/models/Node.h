
#pragma once

#include <string>
#include <cstdint>

struct Node
{
    // Identification
    std::string id;
    std::string hostname;

    // Operating system
    std::string operatingSystem;

    // Hardware specifications
    int cpuCores = 0;
    std::uint64_t ramMb = 0;

    // Live resource usage (percentage)
    double cpuUsage = 0.0;
    double ramUsage = 0.0;

    // Node status
    bool isOnline = false;
    bool isBusy = false;
};

