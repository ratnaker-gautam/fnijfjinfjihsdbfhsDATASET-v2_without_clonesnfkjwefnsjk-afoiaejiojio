//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LENGTH 64

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port for HTTP
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr); // local host

    int ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        perror("connect failed");
        return 1;
    }

    char buffer[256];
    int port = 0;
    while (1) {
        bzero(buffer, 256);
        ret = recv(sock, buffer, 256, 0);
        if (ret < 0) {
            perror("recv failed");
            break;
        }
        port = atoi(buffer);
        if (port > 0 && port < 65536) {
            printf("%d is open on %s\n", port, inet_ntoa(server_addr.sin_addr));
        }
    }

    close(sock);
    return 0;
}