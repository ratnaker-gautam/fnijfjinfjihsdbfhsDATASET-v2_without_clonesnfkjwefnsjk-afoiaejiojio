//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// Server-side code

int main() {
    int server_fd, new_socket;
    struct sockaddr_in server_address;
    int addr_size = sizeof(server_address);

    // Initialize socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Fill in server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(5000);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to a port
    if (bind(server_fd, (struct sockaddr *)&server_address, addr_size) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("ERROR on listening");
        exit(EXIT_FAILURE);
    }

    // Accept a connection and spawn a new process
    if ((new_socket = accept(server_fd, NULL, NULL)) < 0) {
        perror("ERROR on accept");
        exit(EXIT_FAILURE);
    }

    // Close the listening socket
    close(server_fd);

    // Fork a child process to handle the connection
    if (fork() == 0) {
        // Child process code goes here
        // Implement your unique C Email Client example program here
        //...

        // Close the socket after processing the connection
        close(new_socket);

        // Exit the child process
        exit(EXIT_SUCCESS);
    } else {
        // Parent process code goes here
        // Implement your unique C Email Client example program here
        //...

        // Close the listening socket
        close(server_fd);

        // Exit the parent process
        exit(EXIT_SUCCESS);
    }

    return 0;
}