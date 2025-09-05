#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]){
    int status;
    struct addrinfo hints;
    struct addrinfo *servInfo;

    memset(&hints, 0, sizeof(hints)); // Empty out struct
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE; // fill in the IP for me

    if ((status = getaddrinfo("192.168.1.1", "3490", &hints, &servInfo)) != 0) {
        fprintf(stderr, "gai error: %s\n", gai_strerror(status));
        exit(1);
    }
    printf("[ip-addr]\t%x\n",servInfo->ai_addr->sa_data);
    freeaddrinfo(servInfo); // free the linked-list
    return 0;
}

