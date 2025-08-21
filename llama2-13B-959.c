//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    if (strncmp(buffer, "HELLO", 5) != 0) {
        printf("Invalid request, closing connection...\n");
        close(client_sock);
    } else {
        printf("Hello, client! You are connected on port %d\n", PORT);
    }

    close(client_sock);
    return 0;
}