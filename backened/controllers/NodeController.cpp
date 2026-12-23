#include "../models/Node.h"
#include "NodeController.h"
#include "../services/NodeService.h"
#include <drogon/HttpResponse.h>
#include <json/value.h>
#include <string>

void NodeController::registerNode(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback
)
{
    // Get JSON body from the request
    auto json = req->getJsonObject();

    // Check whether JSON exists
    if (!json)
    {
        Json::Value error;
        error["success"] = false;
        error["message"] = "Invalid JSON body";

        auto response = HttpResponse::newHttpJsonResponse(error);
        response->setStatusCode(k400BadRequest);

        callback(response);
        return;
    }

    Node node;

    // Extract node information
    node.hostname = (*json)["hostname"].asString();
    node.operatingSystem = (*json)["os"].asString();

    node.cpuCores = (*json)["cpu_cores"].asInt();
    node.ramMb = (*json)["ram_mb"].asInt64();

    NodeService service;
    std::string errorMessage;

    if (!service.registerNode(node, errorMessage))
    {
        Json::Value error;
        error["success"] = false;
        error["message"] = errorMessage;

        auto response = HttpResponse::newHttpJsonResponse(error);
        response->setStatusCode(k400BadRequest);

        callback(response);
        return;
    }
    // Create successful response
    Json::Value result;

    result["success"] = true;
    result["message"] = "Node registered successfully";
    result["node"]["hostname"] = node.hostname;
    result["node"]["os"] = node.operatingSystem;
    result["node"]["cpu_cores"] = node.cpuCores;
    result["node"]["ram_mb"] = node.ramMb;

    auto response = HttpResponse::newHttpJsonResponse(result);

    callback(response);
}

