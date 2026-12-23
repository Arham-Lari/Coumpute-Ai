#pragma once

#include <drogon/HttpController.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <functional>

using namespace drogon;

class NodeController : public drogon::HttpController<NodeController>
{
    public:

        METHOD_LIST_BEGIN

            ADD_METHOD_TO(
                    NodeController::registerNode,
                    "/api/v1/nodes/register",
                    Post
                    );

        METHOD_LIST_END

            void registerNode(
                    const HttpRequestPtr &req,
                    std::function<void(const HttpResponsePtr &)> &&callback 
                    );

};
