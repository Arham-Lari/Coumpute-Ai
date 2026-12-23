
#pragma once

#include "../models/Node.h"
#include <string>

class NodeService
{
public:

    bool registerNode(
        const Node &node,
        std::string &error
    ) const;
};

