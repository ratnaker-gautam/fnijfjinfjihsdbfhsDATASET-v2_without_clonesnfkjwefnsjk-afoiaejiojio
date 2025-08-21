//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// Define a function to handle incoming connections
void handle_client(int client_socket) {
    // Receive data from client
    char buffer[1024];
    int n = recv(client_socket, buffer, 1024, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }
    printf("Received: %s\n", buffer);

    // Send a response back to the client
    char response[1024];
    sprintf(response, "Hello, client!\n");
    n = send(client_socket, response, strlen(response), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }
    printf("Sent: %s\n", response);

    // Close the client connection
    close(client_socket);
}

int main() {
    int server_socket;
    int client_socket;

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up socket options
    int yes = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // Set up address structure
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(5000);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port 5000\n");

    // Accept incoming connections
    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_len = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_len);
        if (client_socket < 0) {
            perror("accept");
            exit(1);
        }
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}