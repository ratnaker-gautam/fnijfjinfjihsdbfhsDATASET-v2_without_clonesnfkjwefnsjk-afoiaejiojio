//Falcon2-11B DATASET v1.0 Category: Networking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 12345

int main(int argc, char *argv[]) {
    int server_fd, client_fd, n;
    struct sockaddr_in server, client;
    char buffer[1024];

    if (argc!= 2) {
        printf("Usage: %s <client_ip>\n", argv[0]);
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(PORT);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(1);
    }

    if (connect(server_fd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("connect failed");
        exit(1);
    }

    if ((client_fd = accept(server_fd, (struct sockaddr *)&client, (socklen_t *)&n)) == -1) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection from %s:%d established\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));
    while ((n = recv(client_fd, buffer, sizeof(buffer), 0)) > 0) {
        printf("Received: %s\n", buffer);
        if (strstr(buffer, "quit")!= NULL) {
            printf("Closing connection...\n");
            close(client_fd);
            break;
        }
        if (send(client_fd, buffer, n, 0) == -1) {
            perror("send failed");
            break;
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}