#include <pybind11/pybind11.h>
#include <thread>
#include "server.cpp" // your full server logic

namespace py = pybind11;

std::thread server_thread;

void start_server() {
    server_thread = std::thread([]() {
        main();  // run your server's main loop
    });
    server_thread.detach();
}

void publish_message(const std::string &topic, const std::string &msg) {
    // Later, you can directly connect to your server socket and send PUB commands
    // or call your PubSub object’s publish() method if exposed globally.
}

PYBIND11_MODULE(pubsub, m) {
    m.def("start_server", &start_server, "Start the C++ PubSub server");
    m.def("publish_message", &publish_message, "Publish a message to a topic");
}
