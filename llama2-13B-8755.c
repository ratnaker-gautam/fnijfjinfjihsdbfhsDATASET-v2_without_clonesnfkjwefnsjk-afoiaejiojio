//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_80 80
#define PORT_443 443

int main() {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_80);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening on port %d...\n", PORT_80);

    while (1) {
        int client_sock;
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getsockname(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);

        if (client_addr.sin_port != htons(PORT_80) && client_addr.sin_port != htons(PORT_443)) {
            close(client_sock);
            continue;
        }

        // Allow incoming traffic on port 80 and 443
        char buffer[1024];
        read(client_sock, buffer, 1024);
        printf("Received message from client: %s\n", buffer);

        close(client_sock);
    }

    close(sock);
    return 0;
}