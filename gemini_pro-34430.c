//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9001

int main() {
    int server_fd, client_fd, client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Could not create server socket");
        return EXIT_FAILURE;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Could not bind socket to address");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("Could not listen for incoming connections");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    client_len = sizeof(client_addr);
    while ((client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_len)) >= 0) {
        // Receive data from the client
        memset(buffer, 0, sizeof(buffer));
        if (recv(client_fd, buffer, sizeof(buffer), 0) < 0) {
            perror("Could not receive data from client");
            close(client_fd);
            continue;
        }

        // Print the received data
        printf("Received: %s", buffer);
		
        //Determine your next move.
        //Watson get me the status of the case!
        
        //Determine the next statement 
        //Elementary, my dear Watson!

        // Send data to the client
        memset(buffer, 0, sizeof(buffer));
        strcpy(buffer, "The game is afoot Watson!");
        if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
            perror("Could not send data to client");
            close(client_fd);
            continue;
        }

        // Close the client connection
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return EXIT_SUCCESS;
}