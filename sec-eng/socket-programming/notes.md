# Socket Programming
*09/03*
Types of sockets are DARPA internet addresses (Internet sockets), path names on a local node (Unix Sockets), CCITT x.25 addresses (X.25 sockets, which can be ignored) and unix flavor dependent sockets
Look into raw sockets (very powerful type of internet socket)
Two types of internet sockets:
- Stream sockets (SOCK_STREAM)
    - Utilizes TCP, arrives in order and is error-free (most likely due to TCP being used and not necessarily the socket itself)
- Datagram sockets (SOCK_DGRAM) / connectionless sockets
    - Utilizes UDP and is error-free on arrival (if it arrives)
    - tftp and dhcpcd uses UDP and has their own protocol on top of UDP with sends an ACK packet. If no reply is send back then re-transmission of the packet is performed until sender recieves an ACK.
    - Used by games, audio and video
Sending data with stream sockets is just send()
Sending data with datagram sockets is just encapsulating the packet in some method and sendto()'ing it out.

Kernel builds the transport layer and internet layer for you while hardware does hte network access layer.
IPv6
::1 means loopback address
To represent an IPv4 as an IPv6 address, we can use the notation "::ffff:ipv4.addr"

/etc/services file shows all the well-known port numbers

Network Byte Order - bytes in a network that are stored as big-endian
Host Byte Order - order of the bytes is based on the host's byte order, e.g intel is little-endian and everything else is usually big-endian
Byte order becomes important when building packets and filling out data structures which are two-byte and four-byte numbers.
Functions that convert to the corresponding byte format
htons() 	host to network short
htonl() 	host to network long
ntohs() 	network to host short
ntohl() 	network to host long

## structs
`addrinfo` will be our go-to structure for creating sockets and `getaddrinfo()` returns a ptr to a new linked list with this structure
addrinfo structure
    int              ai_flags;     // AI_PASSIVE, AI_CANONNAME, etc.
    int              ai_family;    // AF_INET, AF_INET6, AF_UNSPEC
    int              ai_socktype;  // SOCK_STREAM, SOCK_DGRAM
    int              ai_protocol;  // use 0 for "any"
    size_t           ai_addrlen;   // size of ai_addr in bytes
    struct sockaddr *ai_addr;      // struct sockaddr_in or _in6
    char            *ai_canonname; // full canonical hostname

    struct addrinfo *ai_next;      // linked list, next node
`sockaddr` holds socket address information for many types of sockets
sockaddr structure
    unsigned short    sa_family;    // address family, AF_xxx
    char              sa_data[14];  // 14 bytes of protocol address
sa_family will be either AF_INET or AF_INET6 when working with internet sockets

`sockaddr_in` socket address but only for IPv4 -- can be casted to a ptr of struct sockaddr and vice-versa
sockaddr_in structure
    short int          sin_family;  // Address family, AF_INET
    unsigned short int sin_port;    // Port number
    struct in_addr     sin_addr;    // Internet address
    unsigned char      sin_zero[8]; // Same size as struct sockaddr
sin_zero is padding and should be set to all zeros with memset(). sa_family should be set to AF_INET and sin_port msut be in a Network Byte Order (htons())
`sockaddr_in6` socket address only for IPv6
struct sockaddr_in6 {
    u_int16_t       sin6_family;   // address family, AF_INET6
    u_int16_t       sin6_port;     // port, Network Byte Order
    u_int32_t       sin6_flowinfo; // IPv6 flow information
    struct in6_addr sin6_addr;     // IPv6 address
    u_int32_t       sin6_scope_id; // Scope ID
};

struct in6_addr {
    unsigned char   s6_addr[16];   // IPv6 address
};
`sockaddr_storage` is a fail-safe if we don't know if the ip address is IPv4 or IPv6
sockaddr_storage structure
    sa_family_t  ss_family;     // address family

    // all this is padding, implementation specific, ignore it:
    char      __ss_pad1[_SS_PAD1SIZE];
    int64_t   __ss_align;
    char      __ss_pad2[_SS_PAD2SIZE];

## Converting from viewable to network bytes
inet_pton() || Presentation to network or printable to network converts said "printable" address into the corresponding bytes for processing
inet_pton returns -1 on error, 0 if addr is messed up, > 0 successful
`inet_pton(AF_INET, "10.12.110.57", &(sa.sin_addr));`
inet_ntop() || Network to presentation or network printable converts byte address to "printable" address
`inet_ntop(AF_INET, &(sa.sin_addr), ip4, INET_ADDRSTRLEN);`
INET_ADDRSTRLEN holds the largest IPv4 address
NAT is handled by firewall
IPv6 private networks start with fdXX: (in the future fcXX:)

## Sockets and binding
*09/04*
socket() structure
int socket(int domain, int type, int protocol) -- domain is PF_INET/PF_INET6, type is SOCK_STREAM/SOCK_DGRAM and protocol is set to 0 to choose the proper protocol for the given type (tcp or udp)
Once we getaddrinfo() the query we want, we can pass information from the resultant into the socket() to create a socket.

bind() structure
int bind(int sockfd, struct sockaddr *my_addr, int addrlen)

### Pre-getaddrinfo() programming 🦖
In the modern age, we call getaddrinfo() to get the required information then create the socket and bind it. Older code packs the struct sockaddr_in before calling bind() and does not hold your hand as much.
Note this code is IPv4-Specific but works the same for IPv6 (Change INADDR_ANY to in6addr_any || a macro exists for this as well IN6ADDR_ANY_INIT)
Example of older socket programming
```
int sockfd;
struct sockaddr_in my_addr;

sockfd = socket(PF_INET, SOCK_STREAM, 0);

my_addr.sin_family = AF_INET;
my_addr.sin_port = htons(MYPORT);     // short, network byte order
my_addr.sin_addr.s_addr = inet_addr("10.12.110.57");
memset(my_addr.sin_zero, '\0', sizeof my_addr.sin_zero);

bind(sockfd, (struct sockaddr *)&my_addr, sizeof my_addr);
```

### "Address already in use" ⚠️
When we try to rerun the server and bind(), it tosses a "address already in use" error. This error is caused by the socket hanging around in the kernel and hogging the port. The solution is to either wait or a piece of code to allow reuse of the port
```
int yes = 1;
setsockopt(listener, SOL_SOCKET,SO_REUSEADDR, &yes, sizeof yes);
```
There are times where if we just connect() to a remote machine and don't care what the port is, the system will just provide us with a random unused port.

## Connecting to the socket
connect() structure
int connect(int sockfd, struct sockaddr * serv_addr, int addrlen);
Connecting to a socket
```
setup hints
make a socket (w/ or w/o bind)
connect(sockfd, res->ai_addr, res->ai_addrlen)
```
If we don't bind the socket, we will recieve a random unused port number instead of a hard-coded one.

## Waiting for incoming connections and handle them
This process requires two steps: listen() then accept()'ing them
listen() structure
int listen(int sockfd, int backlog) -- backlog is # of conns allowed on incoming queue
Listen waits for incoming connections
listen returns -1 and sets errno on error

accept() structure
int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen) -- addr will usually be a ptr to local struct sockaddr_storage
accept returns -1 and sets errno on error
accept() accepts the first item in the backlog and makes a new fd to start communication.

The listen() function makes one socket descriptor then when accept is called it returns a new socket descriptor to start communications; so there are two socket fds.

Process to process incoming connections
```
getaddrinfo();
socket();
bind();
listen();
accept();
```

## Communicating with the new accepted TCP connection
There are two functions for communication: send() and recv()
send() structure
int send(int sockfd, const void *msg, int len, int flags) -- len is size of the msg, set flags to 0 (refer to man pages for more info on the flags)
send returns -1 and sets errno on error
returns number of bytes sent out - might be less than number told to send
There is a limitation on how much data can actually be sent, if we send a big piece of data it will send as much as it can and then trust us to send the rest later. The limit is less than 1K or so that can be sent in one go. For anything that is huge, it would be the best bet to chop it up into segments and send it accordingly.

recv() structure
int recv(int sockfd, void *buf, int len, int flags) -- set flags to 0 (refer to man pages for more info on the flags)
recv returns -1 and sets errno on error, returns 0 which means remote side has closed connection for us.

## Communicating with the UDP connections
The two functions of communication: sendto() and recvfrom() works just like send and recv but they just need the dst addr and size of that dst addr structure.
sendto() structure
int sendto(int sockfd, const void *msg, int len, unsigned int flags, const struct sockaddr *to, socklen_t tolen) -- to is the dst addr and tolen is the size of to or size of struct sockaddr_storage
sendto returns -1 and sets errno on error, returns # of bytes sent (but the limitation still applies like send())

recvfrom() structure
int recvfrom(int sockfd, void *buf, int len, unsigned int flags, struct sockaddr *from, int *fromlen) -- from is ptr to struct sockaddr_storage filled with IP address and port of origin machine and fromlen returns contains length of the addr stored in from

We are using sockaddr_storage instead of sockaddr_in or sockaddr_in6 due to the flexibility to accept either IPv4 or IPv6 and no restriction to just one type.

Datagram sockets can use connect() with send() and recv() as the communication functions and the interface will automatically add the dst and src info.

## Stopping communication with said socket
close(sockfd) - frees the socket descriptor 
int shutdown(int sockfd, int how) -- changes usability of socket
how     Effect
0 	    Further receives are disallowed
1 	    Further sends are disallowed
2 	    Further sends and receives are disallowed (like close())

## Other
getpeername() - who is at the other end of connected stream socket
getpeername() structure
int getpeername(int sockfd, struct sockaddr *addr, int *addrlen) - addr holds the information about who is on the other side
Once we have the address it needs to be converted to presentation, we can use the following functions: inet_ntop(), getnameinfo(), gethostbyaddr()
Note: if the other computer is running a ident daemon we can also pull up the login name but by default this is not present.

gethostname() - returns name of computer that program is running on
gethostname() structure
int gethostname(char *hostname, size_t size) -- hostname will contain the found hostname
returns 0 on success and -1 on error and setting errno

