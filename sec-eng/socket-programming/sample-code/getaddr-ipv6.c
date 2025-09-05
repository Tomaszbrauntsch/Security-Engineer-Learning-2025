#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>

/*
Make program that gets both the ipv4 and ipv6 addr of a site
*/

/*
Created on 09/04/25
TomB
Utilized beej's guide on creating this code (pretty much one-to-one due to it's low complexity)
https://beej.us/guide/bgnet/html/split/system-calls-or-bust.html#getaddrinfoprepare-to-launch
*/

int main(int argc, char *argv[]){
    int status;
    struct addrinfo hints, *currAddr, *raw_ipaddrs;
    char ipstr[INET6_ADDRSTRLEN];
    void * addr;
    struct sockaddr_in *ipv4;
    struct sockaddr_in6 *ipv6;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family= AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    status = getaddrinfo("www.example.net", NULL, &hints, &raw_ipaddrs);
    
    for(currAddr = raw_ipaddrs; currAddr != NULL; currAddr = currAddr->ai_next){
        if(currAddr->ai_family == AF_INET){
            ipv4 = (struct sockaddr_in *) currAddr->ai_addr;
            addr = &(ipv4->sin_addr);
        }
        else {
            ipv6 = (struct sockaddr_in6 *) currAddr->ai_addr;
            addr = &(ipv6->sin6_addr);
        }
        inet_ntop(currAddr->ai_family, addr, ipstr, sizeof(ipstr));
        printf("[IP Address]\t%s\n", ipstr);
    }
    freeaddrinfo(raw_ipaddrs);
    return 0;
}