//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_CLIENTS 5

struct client_info {
    int sock;
    char name[50];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENTS);

    while (1) {
        struct client_info client;
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        // Read name from client
        read(client_sock, client.name, 50);
        printf("New client connected: %s\n", client.name);

        // Handle client requests
        while (1) {
            char buffer[1024];
            int bytes_read = read(client_sock, buffer, 1024);
            if (bytes_read < 0) {
                perror("Read failed");
                break;
            }

            // Send response
            char *message = "Hello, world!";
            send(client_sock, message, strlen(message), 0);
        }

        close(client_sock);
    }

    return 0;
}