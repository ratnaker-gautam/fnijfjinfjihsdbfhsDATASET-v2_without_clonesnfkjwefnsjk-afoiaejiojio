//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: innovative
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int sockfd, n, bytes_sent, bytes_recv;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for a connection...\n");

    if ((n = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&bytes_recv)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    if (send(sockfd, "Hello, World!", 13, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    printf("Sent: %s\n", buffer);

    if (recv(sockfd, buffer, 1024, 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", buffer);

    close(sockfd);
    return 0;
}