//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_socket, new_socket, bytes_received, n;
    struct sockaddr_in server_address, client_address;
    char buffer[256];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        printf("Error binding to port 8080\n");
        return 1;
    }

    if (listen(server_socket, 5) < 0) {
        printf("Error listening on port 8080\n");
        return 1;
    }

    printf("Waiting for a connection...\n");
    new_socket = accept(server_socket, (struct sockaddr *)&client_address, (socklen_t*)&n);

    if (new_socket < 0) {
        printf("Error accepting connection\n");
        return 1;
    }

    printf("Connection from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

    while (1) {
        bytes_received = recv(new_socket, buffer, sizeof(buffer), 0);
        if (bytes_received < 0) {
            printf("Error receiving data from client\n");
            return 1;
        }

        printf("Received data: %s\n", buffer);

        if (strcmp(buffer, "quit") == 0) {
            break;
        }

        send(new_socket, buffer, sizeof(buffer), 0);
    }

    close(new_socket);
    close(server_socket);

    return 0;
}