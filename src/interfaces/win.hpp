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
    in_addr ip;
    int prefixLength;
};

std::vector<Interface> get_interfaces();

void display_interfaces();

std::string send_arp(in_addr destIp, in_addr srcIp);