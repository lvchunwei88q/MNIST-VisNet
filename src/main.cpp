#include <httplib.h>

#include <cstdio>
#include <cstdlib>

namespace {

const char kIndexHtml[] =
    "<!doctype html>\n"
    "<html lang=\"zh-CN\">\n"
    "<head><meta charset=\"utf-8\"><title>MNIST-VisNet</title></head>\n"
    "<body style=\"margin:0;height:100vh;display:flex;align-items:center;"
    "justify-content:center;background:#0a0b0e;color:#e7e8ec;"
    "font:16px/1.6 system-ui,sans-serif\">\n"
    "  <h1>Hello</h1>\n"
    "</body>\n"
    "</html>\n";

}  // namespace

int main(int argc, char** argv) {
    const char* host = "127.0.0.1";
    int port = 8080;
    if (argc > 1) {
        port = std::atoi(argv[1]);
        if (port <= 0 || port > 65535) {
            std::fprintf(stderr, "invalid port: %s\n", argv[1]);
            return 1;
        }
    }

    httplib::Server server;

    server.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(kIndexHtml, "text/html; charset=utf-8");
    });

    std::printf("listening on http://%s:%d\n", host, port);
    std::fflush(stdout);

    if (!server.listen(host, port)) {
        std::fprintf(stderr, "failed to listen on %s:%d\n", host, port);
        return 1;
    }
    return 0;
}