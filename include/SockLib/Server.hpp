#ifndef SOCK_LIB_SERVER
#define SOCK_LIB_SERVER
#include <SockLib/Helper.hpp>
#include <SockLib/Sock.hpp>
#include <cstdint>

namespace SockLib
{
    class Server
    {
    public:
        enum class Reachability : std::uint8_t
        {
            LOOPBACK_ONLY,
            FULLY_REACHABLE
        };
        enum class IPver : std::uint8_t
        {
            IPV4_ONLY,
            IPV6_ONLY,
            BOTH_IPV4N6
        };

        Server(const SockLib::Server &other) = delete;
        SockLib::Server &operator = (const SockLib::Server &other) = delete;
        Server(SockLib::Server &&other) noexcept;
        SockLib::Server &operator = (SockLib::Server &&other) noexcept;

        Server(std::uint16_t port, SockLib::Server::Reachability reachability, SockLib::Server::IPver ipVersion);
        SockLib::Sock accept(void) const;

        #ifdef _WIN32 // SockLib::Helper::Sock is not used for explicit method signature.
        SOCKET getRawServerSock(void) const;
        #elif defined(__linux__) || defined(__APPLE__)
        int    getRawServerSock(void) const;
        #endif

    private:
        // This is used to safely assert before construction.
        static SockLib::Sock initServer(std::uint16_t port, SockLib::Server::Reachability reachability, SockLib::Server::IPver ipVersion);

        SockLib::Sock m_serverSock;
    };
}
#endif // SOCK_LIB_SERVER