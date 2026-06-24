#include <iostream>
#include <winsock2.h>
#include <iphlpapi.h>

#pragma comment(lib, "iphlpapi.lib")

using namespace std;

int main()
{
    ULONG size = 0;
    ULONG ret;
    ret = GetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_GATEWAYS, NULL, NULL, &size);
    if (ret != NO_ERROR)
    {
        cout << "Error in fetching interfaces buffer size" << endl;
        return 0;
    }
    IP_ADAPTER_ADDRESSES *interfaces = (IP_ADAPTER_ADDRESSES *)malloc(size);
    ret = GetAdaptersAddresses(AF_INET, GAA_FLAG_INCLUDE_GATEWAYS, NULL, interfaces, &size);
    if (ret != NO_ERROR)
    {
        cout << "Error in fetching interfaces" << endl;
        return 0;
    }
    IP_ADAPTER_ADDRESSES *temp = interfaces;
    while (temp != nullptr)
    {
        wcout << temp->FriendlyName << endl;
        temp = temp->Next;
    }
    return 0;
}