
#include <string>
#include <iostream>

struct ARPRequest {
    std::string targetIP;
    std::string resolvedMAC = "NAO RESOLVIDO";

    ARPRequest(const std::string& ip) : targetIP(ip) {}
};