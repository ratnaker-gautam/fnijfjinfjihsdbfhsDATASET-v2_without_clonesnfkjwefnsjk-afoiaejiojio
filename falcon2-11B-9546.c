//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    struct sockaddr_in address;
    int sockfd, new_socket, optval, optlen;
    char buffer[MAXLINE];
    struct sockaddr_in from_address;
    int addrlen = sizeof(from_address);
    char* hostname;
    int port_no;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    hostname = argv[1];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Error opening socket\n");
        exit(1);
    }

    bzero((char *) &address, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr(hostname);
    address.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        fprintf(stderr, "Error connecting to %s\n", hostname);
        exit(1);
    }

    memset(buffer, '\0', MAXLINE);

    while (1) {
        new_socket = accept(sockfd, (struct sockaddr *)&from_address, &addrlen);
        if (new_socket < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        if (strncmp(buffer, "HELLO\n", 6) == 0) {
            printf("Welcome, stranger!\n");
            exit(0);
        }

        optval = 1;
        optlen = sizeof(optval);
        setsockopt(new_socket, SOL_SOCKET, SO_REUSEADDR, &optval, optlen);
        close(new_socket);
    }

    return 0;
}