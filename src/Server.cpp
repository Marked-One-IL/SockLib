#include <SockLib/Server.hpp>
#include <cassert>

SockLib::Server::Server(SockLib::Server &&other) noexcept :
    m_serverSock(std::move(other.m_serverSock))
{
}
SockLib::Server &SockLib::Server::operator = (SockLib::Server &&other) noexcept
{
    this->m_serverSock = std::move(other.m_serverSock);
	return *this;
}

SockLib::Server::Server(std::uint16_t port, SockLib::Server::Reachability reachability, SockLib::Server::IPver ipVersion) :
    m_serverSock(SockLib::Server::initServer(port, reachability, ipVersion))
{
}
SockLib::Sock SockLib::Server::accept(void) const
{
    return SockLib::Sock(SockLib::Helper::accept(this->m_serverSock.m_sock));
}

SockLib::Sock SockLib::Server::initServer(std::uint16_t port, SockLib::Server::Reachability reachability, SockLib::Server::IPver ipVersion)
{ assert((reachability == SockLib::Server::Reachability::LOOPBACK_ONLY) || (reachability == SockLib::Server::Reachability::FULLY_REACHABLE));
  assert((ipVersion == SockLib::Server::IPver::IPV4_ONLY) || (ipVersion == SockLib::Server::IPver::IPV6_ONLY) || (ipVersion == SockLib::Server::IPver::BOTH_IPV4N6));

    return SockLib::Sock(SockLib::Helper::serverInit(static_cast<SockLib::Helper::PortType>(port),
        reachability == SockLib::Server::Reachability::LOOPBACK_ONLY ? true : false,
        ipVersion == SockLib::Server::IPver::IPV4_ONLY || ipVersion == SockLib::Server::IPver::BOTH_IPV4N6 ? true : false,
        ipVersion == SockLib::Server::IPver::IPV6_ONLY || ipVersion == SockLib::Server::IPver::BOTH_IPV4N6 ? true : false));
}

#ifdef _WIN32 // Helper::Sock is not used for explicit method signature.
SOCKET SockLib::Server::getRawServerSock(void) const
{
    return this->m_serverSock.getRawSock();
}
#elif defined(__linux__) || defined(__APPLE__)
int SockLib::Server::getRawServerSock(void) const
{
    return this->m_serverSock.getRawSock();
}
#endif