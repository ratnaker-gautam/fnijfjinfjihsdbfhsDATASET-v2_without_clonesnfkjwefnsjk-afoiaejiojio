//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_info {
    int sock;
    socklen_t client_len;
    struct sockaddr_in client;
};

void handle_connection(int sock) {
    char buffer[1024];
    int bytes_recv;
    struct server_info *server_info = (struct server_info *)sock;

    while (1) {
        printf("Client connected. Waiting for message...\n");
        bytes_recv = recv(sock, buffer, 1024, 0);
        if (bytes_recv < 0) {
            perror("recv() failed");
            exit(EXIT_FAILURE);
        }
        printf("Received message: %s\n", buffer);

        // Process the message here
        // ...

        send(sock, "Hello, client!", 13, 0);
    }
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    struct server_info server_info;
    server_info.sock = sock;
    server_info.client_len = sizeof(server_addr);
    server_info.client = server_addr;

    while (1) {
        int client_sock = accept(sock, (struct sockaddr *)&server_addr, &server_info.client_len);
        if (client_sock < 0) {
            perror("accept() failed");
            exit(EXIT_FAILURE);
        }

        handle_connection(client_sock);
    }

    close(sock);
    return 0;
}