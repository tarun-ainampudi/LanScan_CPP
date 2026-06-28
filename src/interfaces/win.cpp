#include <iostream>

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
        in_addr ip_parts = ip->sin_addr;
        inet_ntop(AF_INET, &ip_parts, iface.ip, INET_ADDRSTRLEN);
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
        wcout << "   Name: " << (*i).name << endl;
        cout << "   IP: " << (*i).ip << endl;
        cout << "   Prefix Length: " << (*i).prefixLength << endl;
    }
}