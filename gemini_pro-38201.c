//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_START 1
#define PORT_END 65535
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *ip_address = argv[1];

    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_START);
    server_addr.sin_addr.s_addr = inet_addr(ip_address);

    int port, result;

    for (port = PORT_START; port <= PORT_END; port++) {
        server_addr.sin_port = htons(port);

        result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

        if (result == 0) {
            printf("Port %d is open\n", port);
        }
    }

    close(sockfd);

    return EXIT_SUCCESS;
}