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
        Interface iface;
        iface.name = temp->FriendlyName;
        SOCKADDR_IN *ip = (SOCKADDR_IN *)temp->FirstUnicastAddress->Address.lpSockaddr;
        in_addr ip_parts = ip->sin_addr;
        inet_ntop(AF_INET, &ip_parts, iface.ip, INET_ADDRSTRLEN);
        ifaces.push_back(iface);
    }
    free(interfaces);
    return ifaces;
}

void display_interfaces()
{
    vector<Interface> ifaces = get_interfaces();
    for (auto i = ifaces.cbegin(); i != ifaces.cend(); i++)
    {
        wcout << (*i).name << endl;
        cout << (*i).ip << endl;
    }
}