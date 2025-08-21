//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: cheerful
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
    struct sockaddr_in client_addr;
};

void handle_connection(int sock) {
    char buffer[256];
    int bytes_read;

    printf("New connection from client!\n");

    while (1) {
        bytes_read = recv(sock, buffer, 256, 0);
        if (bytes_read < 1) break;
        printf("Client message: %s\n", buffer);

        // Handle client message here
        send(sock, "Hello, client!", 13, 0);
    }

    close(sock);
    printf("Client disconnected\n");
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    struct server_info si;
    si.sock = sock;
    si.client_len = sizeof(struct sockaddr_in);
    si.client_addr = server_addr;

    while (1) {
        int client_sock = accept(sock, (struct sockaddr *)&si.client_addr, &si.client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        handle_connection(client_sock);
        close(client_sock);
    }

    close(sock);
    return 0;
}