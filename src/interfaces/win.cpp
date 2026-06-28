#include <iostream>
#include <sstream>
#include <iomanip>

#include "win.hpp"

using namespace std;

vector<Interface> get_interfaces()
{
    vector<Interface> ifaces;
    ULONG size = 0;
    ULONG ret;
    ret = GetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_GATEWAYS, NULL, NULL, &size);
    if (ret != ERROR_BUFFER_OVERFLOW)
    {
        cout << "Error in fetching interfaces buffer size" << endl;
        return ifaces;
    }
    IP_ADAPTER_ADDRESSES *interfaces = (IP_ADAPTER_ADDRESSES *)malloc(size);
    ret = GetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_GATEWAYS, NULL, interfaces, &size);
    if (ret != NO_ERROR)
    {
        cout << "Error in fetching interfaces" << endl;
        free(interfaces);
        return ifaces;
    }
    for (IP_ADAPTER_ADDRESSES *temp = interfaces; temp; temp = temp->Next)
    {
        if (temp->FirstUnicastAddress == nullptr)
            continue;

        if (temp->FirstUnicastAddress->Address.lpSockaddr == nullptr)
            continue;

        if (temp->FirstUnicastAddress->Address.lpSockaddr->sa_family != AF_INET)
            continue;

        IP_PREFIX_ORIGIN prefixOrigin = temp->FirstUnicastAddress->PrefixOrigin;
        if (prefixOrigin != IP_PREFIX_ORIGIN::IpPrefixOriginDhcp &&
            prefixOrigin != IP_PREFIX_ORIGIN::IpPrefixOriginManual)
        {
            continue;
        }

        Interface iface;
        iface.name = temp->FriendlyName;
        SOCKADDR_IN *ip = (SOCKADDR_IN *)temp->FirstUnicastAddress->Address.lpSockaddr;
        iface.ip = ip->sin_addr;
        iface.prefixLength = temp->FirstUnicastAddress->OnLinkPrefixLength;
        ifaces.push_back(iface);
    }
    free(interfaces);
    return ifaces;
}

void display_interfaces()
{
    vector<Interface> ifaces = get_interfaces();
    cout << "Interfaces:" << endl;
    for (auto i = ifaces.cbegin(); i != ifaces.cend(); i++)
    {
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &i->ip, ip, INET_ADDRSTRLEN);
        wcout << "   Name: " << (*i).name << endl;
        cout << "   IP: " << ip << endl;
        cout << "   Prefix Length: " << (*i).prefixLength << endl;
    }
}

string send_arp(in_addr destIp, in_addr srcIp)
{
    ULONG buffer[2];
    ULONG buffer_len = 6;
    int ret = SendARP(destIp.S_un.S_addr, srcIp.S_un.S_addr, buffer, &buffer_len);
    if (ret != NO_ERROR)
        return "";
    BYTE *mac = reinterpret_cast<BYTE *>(buffer);

    ostringstream oss;

    for (ULONG i = 0; i < buffer_len; ++i)
    {
        if (i != 0)
            oss << ':';

        oss << uppercase
            << hex
            << setw(2)
            << setfill('0')
            << static_cast<int>(mac[i]);
    }

    return oss.str();
}