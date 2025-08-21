//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535
#define MAX_CONNECTIONS 10

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_RANGE_START);
    if (inet_pton(AF_INET, ip_address, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    int num_open_ports = 0;

    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        server_addr.sin_port = htons(port);

        if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
            printf("Port %d is open\n", port);
            num_open_ports++;
        }

        close(sockfd);
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
    }

    printf("Scan complete. %d open ports found.\n", num_open_ports);

    return 0;
}