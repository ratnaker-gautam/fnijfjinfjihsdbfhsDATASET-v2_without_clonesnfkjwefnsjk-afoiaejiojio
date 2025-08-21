//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_data {
    int sock;
    struct sockaddr_in server_addr;
};

void server_listen(int sock) {
    int client_sock;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    while (1) {
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        printf("Client connected from IP %s and port %d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle client request
        char buffer[1024];
        read(client_sock, buffer, 1024);
        printf("Client message: %s\n", buffer);

        // Send response
        char* message = "Hello, client!";
        send(client_sock, message, strlen(message), 0);

        close(client_sock);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct server_data server;
    server.sock = sock;
    server.server_addr.sin_family = AF_INET;
    server.server_addr.sin_addr.s_addr = INADDR_ANY;
    server.server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server.server_addr, sizeof(server.server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        server_listen(sock);
    }

    close(sock);

    return 0;
}