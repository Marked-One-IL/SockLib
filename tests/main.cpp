#include <SockLib/Server.hpp>
#include <SockLib/Sock.hpp>
#include <SockLib/Obj.hpp>
#include <iostream>
#include <exception>
#include <thread>

// Windows and Unix variants have different out of the box valid port ranges.
#ifdef _WIN32
#define PORT 4600
#else
#define PORT 8080
#endif

struct Payload
{
    SockLib::Obj::Int   v1{};
    SockLib::Obj::Float v2{};
    SockLib::Obj::Str   v3{};

private:
    SOCK_LIB_OBJ_DEFINE_PROTOCOL(v1, v2, v3)
};

bool client_test(void)
{
    try {
        SockLib::Sock server = SockLib::Sock::connect(SockLib::Sock::LOOPBACK_IPV4_ADDR, PORT);
        Payload other_payload { 100, 256.256f, "Another Hello, World!" };
        server.sendObj(other_payload);
        Payload my_payload = server.recvObjDynamic<Payload>(1024);

        if (my_payload.v1 != 10 || my_payload.v2 != 25.25f || my_payload.v3 != "Hello, World!") {
            return true;
        }
    }
    catch (const std::exception &e) {
        std::cout << e.what() << '\n';
        return true;
    }

    return false;
}
void server_test(SockLib::Server &server, bool &results)
{
    try {
        SockLib::Sock client = server.accept();

        Payload other_payload { 10, 25.25f, "Hello, World!" };
        client.sendObj(other_payload);

        Payload my_payload = client.recvObjDynamic<Payload>(1024);
        if (my_payload.v1 != 100 || my_payload.v2 != 256.256f || my_payload.v3 != "Another Hello, World!") {
            results = true;
            return;
        }
    }
    catch (const std::exception &e) {
        results = true;
        return;
    }

    results = false;
}

int main()
{
    try {
        bool server_results {};
        SockLib::Server server (PORT, SockLib::Server::Reachability::LOOPBACK_ONLY, SockLib::Server::IPver::IPV4_ONLY);
        std::thread server_thread (server_test, std::ref(server), std::ref(server_results));

        bool client_results = client_test();

        if (server_thread.joinable()) {
            server_thread.join();
        }

        return static_cast<int>(server_results || client_results);
    } catch (const std::exception &e) {
        std::cout << e.what() << '\n';
    }

    return 1;
}