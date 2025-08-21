//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define PORT 12345

int main() {
    int server_socket, client_socket, n;
    struct sockaddr_in server_address, client_address;
    socklen_t client_size;
    char buffer[256];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    listen(server_socket, MAX_CLIENTS);

    while (1) {
        client_size = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_size);

        printf("Client %s:%hu connected\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        while (1) {
            n = read(client_socket, buffer, sizeof(buffer));
            if (n < 0) {
                printf("Error reading from client\n");
                break;
            }
            printf("Received: %s\n", buffer);
            if (strcmp(buffer, "quit") == 0) {
                close(client_socket);
                break;
            }
            write(client_socket, "Hello, Watson! :)", strlen("Hello, Watson! :)"));
            printf("Sent to client: %s\n", buffer);
        }
        printf("Client %s:%hu disconnected\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
        close(client_socket);
    }

    close(server_socket);
    return 0;
}