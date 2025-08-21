//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/tcp.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

void print_ip_address(const struct sockaddr_in *addr) {
    char ip_addr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(addr->sin_addr), ip_addr, INET_ADDRSTRLEN);
    printf("IP Address: %s\n", ip_addr);
}

void print_port(const struct sockaddr_in *addr) {
    printf("Port: %d\n", ntohs(addr->sin_port));
}

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    bzero((char *) &cli_addr, sizeof(cli_addr));
    cli_addr.sin_family = AF_INET;
    cli_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    cli_addr.sin_port = htons(0);

    if ((portno = getsockname(sockfd, (struct sockaddr *) &cli_addr, &n)) < 0) {
        perror("ERROR getting socket name");
        exit(1);
    }

    printf("Local Port: %d\n", portno);
    print_ip_address((struct sockaddr_in *) &cli_addr);
    print_port((struct sockaddr_in *) &serv_addr);

    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("ERROR receiving data");
        exit(1);
    }

    printf("Received data: %s\n", buffer);

    close(sockfd);

    return 0;
}