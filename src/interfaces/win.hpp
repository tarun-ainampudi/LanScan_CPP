#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <vector>
#include <string>

#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "ws2_32.lib")

struct Interface
{
    std::wstring name;
    char ip[INET_ADDRSTRLEN];
    std::string gateway;
    std::string subnet;
};

std::vector<Interface> get_interfaces();

void display_interfaces();