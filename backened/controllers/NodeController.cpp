
#include "NodeController.h"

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

    // Extract node information
    std::string hostname = (*json)["hostname"].asString();
    std::string os = (*json)["os"].asString();

    int cpuCores = (*json)["cpu_cores"].asInt();
    int ramMb = (*json)["ram_mb"].asInt();

    // Validate node information
    if (hostname.empty() || os.empty() ||
        cpuCores <= 0 || ramMb <= 0)
    {
        Json::Value error;
        error["success"] = false;
        error["message"] = "Invalid node information";

        auto response = HttpResponse::newHttpJsonResponse(error);
        response->setStatusCode(k400BadRequest);

        callback(response);
        return;
    }

    // Create successful response
    Json::Value result;

    result["success"] = true;
    result["message"] = "Node registered successfully";
    result["node"]["hostname"] = hostname;
    result["node"]["os"] = os;
    result["node"]["cpu_cores"] = cpuCores;
    result["node"]["ram_mb"] = ramMb;

    auto response = HttpResponse::newHttpJsonResponse(result);

    callback(response);
}

