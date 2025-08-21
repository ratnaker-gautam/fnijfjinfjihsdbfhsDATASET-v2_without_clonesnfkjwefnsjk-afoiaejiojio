//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 8080

int main(int argc, char **argv) {
    int server_socket, new_socket, chars_read, num_bytes;
    struct sockaddr_in server_address, client_address;
    struct timeval timeout;
    char buffer[1024];

    // Create socket file descriptor for server
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address info
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind socket to port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat server is running...\n");

    // Accept a connection
    while (1) {
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_address, (socklen_t*)&num_bytes)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Set timeout for reading from client socket
        timeout.tv_sec = 10;
        timeout.tv_usec = 0;
        setsockopt(new_socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));

        // Receive message from client
        chars_read = recv(new_socket, buffer, sizeof(buffer), 0);

        // Print received message
        printf("%s\n", buffer);

        // Close client socket
        close(new_socket);
    }

    return 0;
}