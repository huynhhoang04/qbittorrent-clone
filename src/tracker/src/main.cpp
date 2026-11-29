#ifndef APP_VERSION
#define APP_VERSION "1.0.0"
#endif

#include <bits/stdc++.h>
#include <csignal>
#include "env.hpp"
#include "tracker_server.hpp"
#include "logger.hpp"

using namespace std;

static TrackerServer* g_server = nullptr;

namespace {

void print_usage(const char* program) {
    cout << "Usage: " << program << " [options]\n"
         << "Options:\n"
         << "  -p, --port <port>        Listening port (default: TRACKER_PORT or 8080)\n"
         << "  -v, --version            Show version information\n"
         << "  -h, --help               Show this help\n";
}

} // namespace

void handle_signal(int signum) {
    Logger log;
    log.warnning("Signal " + to_string(signum) + " received, stopping tracker...");
    if (g_server) g_server->stop();
}

int main(int argc, char* argv[]) {
    Logger log;
    // `.env` is optional; the real environment always takes precedence.
    appenv::load_file(".env");
    int port = appenv::get_int("TRACKER_PORT", 8080, 1, 65535);

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--version" || arg == "-v") {
            cout << "TrackerApp " << APP_VERSION << "\n";
            return 0;
        } else if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else if ((arg == "--port" || arg == "-p") && i + 1 < argc) {
            try {
                port = stoi(argv[++i]);
            } catch (...) {
                log.err("Invalid port number: " + string(argv[i]));
                return 1;
            }
        }
    }

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    TrackerServer server(port);
    g_server = &server;

    log.info("Starting TrackerApp on port " + to_string(port));
    server.start();

    g_server = nullptr;
    log.success("TrackerApp exited cleanly");
    return 0;
}