#include <iostream>

#include "interfaces/win.hpp"

int main()
{
    display_interfaces();
    in_addr dest, src;

    InetPtonA(AF_INET, "192.168.216.238", &dest);
    InetPtonA(AF_INET, "192.168.216.82", &src);

    std::string mac = send_arp(dest, src);
    std::cout << mac << std::endl;
    return 0;
}