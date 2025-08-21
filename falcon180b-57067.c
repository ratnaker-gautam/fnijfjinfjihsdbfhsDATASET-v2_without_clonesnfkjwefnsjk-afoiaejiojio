//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define TRUE 1
#define FALSE 0
#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 10) < 0) {
        printf("Error listening on socket\n");
        close(server_socket);
        return 1;
    }

    printf("Server started on port %d\n", PORT);

    while (TRUE) {
        memset(buffer, 0, BUFFER_SIZE);
        int client_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        while (TRUE) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

            if (bytes_received <= 0) {
                break;
            }

            printf("Received: %s", buffer);

            int sent_bytes = send(client_socket, buffer, strlen(buffer), 0);

            if (sent_bytes <= 0) {
                break;
            }
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}