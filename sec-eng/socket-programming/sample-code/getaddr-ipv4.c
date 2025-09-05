#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>

/*
Retrieve the first ipv4 ip address from a site
Source: https://beej.us/guide/bgnet/html/split/system-calls-or-bust.html#getaddrinfoprepare-to-launch
*/

/*
Created on 09/03/25
TomB
*/

int main(int argc, char *argv[]){
    int status;
    struct addrinfo hints, *raw_addr;
    struct addrinfo *servInfo;

    memset(&hints, 0, sizeof(hints)); // Empty out struct
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;


    status = getaddrinfo("www.njiticc.com", NULL, &hints, &servInfo);
    char ipstr[INET_ADDRSTRLEN];
    void * addr;
    struct sockaddr_in *ipv4;
    // get the pointer to the address itself,
    // different fields in IPv4 and IPv6:
    if (servInfo->ai_family == AF_INET) { // IPv4
        ipv4 = (struct sockaddr_in *)servInfo->ai_addr;
        addr = &(ipv4->sin_addr);

    // convert the IP to a string and print it:
    inet_ntop(servInfo->ai_family, addr, ipstr, sizeof ipstr);
    printf(" [IP Address]\t%s\n", ipstr);
    }

    freeaddrinfo(servInfo); // free the linked list
    return 0;
}

