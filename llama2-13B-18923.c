//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: genius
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
        .sin_port = htons(1024),
        .sin_addr.s_addr = INADDR_ANY
    };

    char* target_ip = "127.0.0.1"; // or any other IP address or domain name
    int target_port = 80; // or any other port number

    int i = 0;
    for (i = 0; i < PORT_RANGE; i++) {
        int client_port = i + 1;
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(client_port),
            .sin_addr = server_addr.sin_addr
        };

        if (connect(sock, (struct sockaddr*)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect failed");
            continue;
        }

        printf("Connected to port %d on %s\n", client_port, target_ip);

        char buffer[1024];
        recv(sock, buffer, 1024, 0);
        printf("Received message from %s:%d: %s\n", target_ip, client_port, buffer);

        send(sock, "Hello, client!", 13, 0);

        close(sock);
    }

    return 0;
}