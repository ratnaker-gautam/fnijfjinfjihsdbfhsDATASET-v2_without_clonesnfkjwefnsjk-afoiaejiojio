//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Initialize variables
    int listen_socket, client_socket, port_number;
    struct sockaddr_in server_address;
    int addrlen = sizeof(server_address);

    // Create a socket and bind it to a port
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);
    bind(listen_socket, (struct sockaddr *)&server_address, sizeof(server_address));

    // Listen for incoming connections
    listen(listen_socket, 5);

    printf("Web server started\n");

    // Accept incoming connections
    while (1) {
        client_socket = accept(listen_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            exit(1);
        }
        else {
            printf("Client connected: %s:%d\n", inet_ntoa(server_address.sin_addr), ntohs(server_address.sin_port));

            // Receive data from the client
            char buffer[1024];
            int bytes_read = recv(client_socket, buffer, 1024, 0);
            if (bytes_read < 0) {
                perror("recv");
                close(client_socket);
                continue;
            }

            // Send data to the client
            send(client_socket, buffer, bytes_read, 0);

            // Close the connection
            close(client_socket);
        }
    }

    close(listen_socket);
    return 0;
}