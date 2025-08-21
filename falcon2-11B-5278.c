//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <sys/socket.h>
#include <string.h>

#define PORT 8080

int main() {
    int sockfd, new_fd, addrlen;
    struct sockaddr_in client_addr, server_addr;
    char buffer[1024];
    struct in_addr client_ip;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sockfd, 5);

    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);
    if (new_fd < 0) {
        printf("ERROR accepting connection");
        exit(EXIT_FAILURE);
    }

    while (1) {
        addrlen = sizeof(client_addr);
        client_ip = *(struct in_addr *)&client_addr.sin_addr;
        inet_ntop(AF_INET, &client_ip, buffer, INET_ADDRSTRLEN);
        printf("Connected to %s\n", buffer);

        while (1) {
            int n = recv(new_fd, buffer, sizeof(buffer), 0);
            if (n < 0) {
                printf("ERROR receiving data\n");
                exit(EXIT_FAILURE);
            }

            printf("Received: %s\n", buffer);
        }
    }

    return 0;
}