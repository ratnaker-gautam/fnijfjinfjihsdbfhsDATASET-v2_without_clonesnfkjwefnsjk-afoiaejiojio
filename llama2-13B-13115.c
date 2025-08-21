//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOST_LEN 1024
#define MAX_PORTS 65536

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 2;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        close(sock);
        return 3;
    }

    char buffer[4096];
    int bytes_read = recv(sock, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("receive failed");
        close(sock);
        return 4;
    }

    printf("Received message: %s\n", buffer);

    // Perform port scanning
    int ports = 0;
    for (int i = 1; i <= MAX_PORTS; i++) {
        struct sockaddr_in port_addr;
        port_addr.sin_family = AF_INET;
        port_addr.sin_port = htons(i);
        inet_pton(AF_INET, argv[1], &port_addr.sin_addr);

        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            continue;
        }

        if (connect(sock, (struct sockaddr *)&port_addr, sizeof(port_addr)) < 0) {
            perror("connection failed");
            close(sock);
            continue;
        }

        char buffer[4096];
        int bytes_read = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes_read < 0) {
            perror("receive failed");
            close(sock);
            continue;
        }

        printf("Port %d is open\n", ntohs(port_addr.sin_port));
        close(sock);
        ports++;
    }

    close(sock);
    printf("Total ports: %d\n", ports);

    return 0;
}