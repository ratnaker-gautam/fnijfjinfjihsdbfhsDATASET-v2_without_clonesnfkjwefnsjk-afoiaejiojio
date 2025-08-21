//Falcon-180B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define PORT 8080

void error_handling(char *message);

int main() {
    int listening_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    // Create socket
    if ((listening_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
    }

    // Set options on the socket
    if (setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
    }

    // Fill in the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to an address and port
    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    // Listen for incoming connections
    if (listen(listening_socket, 3) < 0) {
        error_handling("listen");
    }

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(listening_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            error_handling("accept");
        }

        char buffer[BUFFER_SIZE];
        int bytes_received = 0;

        // Receive data from the client
        while ((bytes_received = recv(new_socket, buffer, BUFFER_SIZE, 0)) > 0) {
            // Filter incoming data
            char filtered_buffer[BUFFER_SIZE];
            int j = 0;

            for (int i = 0; i < bytes_received; i++) {
                if (buffer[i]!= '\r' && buffer[i]!= '\n') {
                    filtered_buffer[j++] = buffer[i];
                }
            }

            filtered_buffer[j] = '\0';

            // Send filtered data back to the client
            send(new_socket, filtered_buffer, j, 0);
        }

        // Close the socket
        close(new_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}