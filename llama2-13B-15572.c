//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 5);

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));

    int bytes_read = read(client_sock, buffer, sizeof(buffer));
    if (bytes_read < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (getpeername(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("getpeername failed");
        exit(EXIT_FAILURE);
    }

    printf("Client IP: %s\n", inet_ntoa(client_addr.sin_addr));

    char *ports = "/dev/urandom";
    int port = 0;
    while (ports[port] != '\0') {
        port++;
    }

    printf("Scanning port %d...\n", port);

    struct sockaddr_in target_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = inet_addr(ports)
    };

    socklen_t target_len = sizeof(target_addr);
    if (getsockname(client_sock, (struct sockaddr *)&target_addr, &target_len) < 0) {
        perror("getsockname failed");
        exit(EXIT_FAILURE);
    }

    printf("Target IP: %s\n", inet_ntoa(target_addr.sin_addr));

    shutdown(client_sock, SHUT_RD);
    close(client_sock);

    return 0;
}