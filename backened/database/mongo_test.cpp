
#include <mongocxx/instance.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/uri.hpp>

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>

#include <cstdlib>
#include <iostream>
#include <stdexcept>

int main()
{
    try
    {
        const char* uriString = std::getenv("MONGODB_URI");

        if (!uriString)
        {
            throw std::runtime_error(
                "MONGODB_URI environment variable is missing"
            );
        }

        // Initialize the MongoDB driver once per application.
        mongocxx::instance instance{};

        // Create a MongoDB client.
        mongocxx::client client{
            mongocxx::uri{uriString}
        };

        // Send a ping command to Atlas.
        auto admin = client["admin"];

        bsoncxx::builder::basic::document ping;
        ping.append(
            bsoncxx::builder::basic::kvp("ping", 1)
        );

        admin.run_command(ping.view());

        std::cout << "MongoDB Atlas connected successfully!"
                  << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "MongoDB connection failed: "
                  << e.what() << std::endl;

        return 1;
    }

    return 0;
}

