//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void init_server(int sock);
void handle_client(int sock);
void send_response(int sock, char *message);

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        init_server(client_sock);

        while (1) {
            char buffer[1024];
            recv(client_sock, buffer, 1024, 0);
            if (strcmp(buffer, "QUIT") == 0) {
                break;
            }

            send_response(client_sock, "Hello, client!");
        }

        close(client_sock);
    }

    close(sock);

    return 0;
}

void init_server(int sock) {
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    printf("Client message: %s\n", buffer);

    send(sock, "Hello, client!", 13, 0);
}

void handle_client(int sock) {
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    printf("Client message: %s\n", buffer);

    if (strcmp(buffer, "QUIT") == 0) {
        close(sock);
        return;
    }

    send_response(sock, "Hello, client!");
}

void send_response(int sock, char *message) {
    send(sock, message, strlen(message), 0);
}