#include "HealthController.h"

void HealthController :: health(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback
)
{
    Json::Value response;

    response["success"] = true;
    response["application"] = "EduCompute AI";
    response["status"] = "running";
    response["version"] = "1.0.0";

    auto result = HttpResponse::newHttpJsonResponse(response);

    callback(result);
}
