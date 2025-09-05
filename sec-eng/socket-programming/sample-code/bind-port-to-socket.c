#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

/*
Created on 09/04/25
TomB
*/

/*
Bind port to socket
*/

int main(int argc, char *argv[]){
    int s;
    int socketStatus;
    struct addrinfo hints, *res;
    
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_falgs = AI_PASSIVE;  // drop this flag if want to bind specific local IP Address

    // socketStatus = ("www.example.net", "http", &hints, &res);
    if((socketStatus = getaddrinfo(NULL, "1234", &hints, &res)) != 0){
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(socketStatus));
        return 2;
    }
    s = socket(res->ai_family, res->ai_socktype , res->ai_protocol);
    bind(s, res->ai_addr, res->ai_addrlen);
    return 0;
}