//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    printf("Scanning ports...\n");

    for (int i = 1; i <= PORT_RANGE; i++) {
        char port_str[6];
        snprintf(port_str, 6, "%d", i);
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(i),
            .sin_addr.s_addr = INADDR_ANY
        };

        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept() failed");
            continue;
        }

        char buffer[1024];
        int bytes_read = read(client_fd, buffer, 1024);
        if (bytes_read < 0) {
            perror("read() failed");
            close(client_fd);
            continue;
        }

        printf("Port %d is open on host %s\n", i, inet_ntoa(client_addr.sin_addr));
        close(client_fd);
    }

    close(sock);
    return 0;
}