//Falcon-180B DATASET v1.0 Category: Chat server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];
    int addr_size;

    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(listen_socket, 5) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addr_size)) < 0) {
            printf("Accept failed\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        send(client_socket, "Welcome to the chat server\n", strlen("Welcome to the chat server\n"), 0);

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(client_socket, buffer, MAX, 0) <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            printf("Message received: %s\n", buffer);

            send(client_socket, buffer, strlen(buffer), 0);
        }
    }

    close(listen_socket);
    return 0;
}