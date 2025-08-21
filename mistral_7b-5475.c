//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: minimalist
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

bool setup_socket(int *socket_desc) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket failed");
        return false;
    }
    *socket_desc = sock;
    return true;
}

void setup_address(struct sockaddr_in *address, int port) {
    address->sin_family = AF_INET;
    address->sin_addr.s_addr = INADDR_ANY;
    address->sin_port = htons(port);
}

int main() {
    int socket_desc, client_sock, c;
    struct sockaddr_in server_address, client_address;
    char buffer[BUFFER_SIZE];
    socklen_t client_len = sizeof(struct sockaddr_in);

    if (!setup_socket(&socket_desc)) {
        exit(EXIT_FAILURE);
    }

    setup_address(&server_address, PORT);

    if (bind(socket_desc, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(socket_desc, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (true) {
        client_sock = accept(socket_desc, (struct sockaddr *)&client_address, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        printf("Connected with client: %s:%d\n",
               inet_ntoa(client_address.sin_addr),
               ntohs(client_address.sin_port));

        while ((c = recv(client_sock, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received packet: %s", buffer);

            // Send the data back to the client
            send(client_sock, buffer, c, 0);
        }

        if (c == 0 || c == -1) {
            printf("Client disconnected\n");
        }

        close(client_sock);
    }

    close(socket_desc);
    return 0;
}