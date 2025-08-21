//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: mathematical
#include <stdio.h>      // For printf
#include <stdlib.h>     // For exit
#include <string.h>     // For memset
#include <unistd.h>     // For close
#include <netinet/in.h> // For sockaddr_in, inet_addr
#include <sys/types.h>  // For data types
#include <sys/socket.h> // For socket functions

#define PORT 8080   // Define the constant PORT value
#define BACKLOG 10  // Max number of connections in queue
#define RESPONSE_TEMPLATE "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Welcome to the Simple C Web Server!</h1><p>Current Request: %d</p></body></html>"

// Function to construct the response based on the request number
char* respond(int request_number) {
    char* response = malloc(1024);
    if (response != NULL) {
        snprintf(response, 1024, RESPONSE_TEMPLATE, request_number);
    }
    return response;
}

// The main function where the execution begins
int main() {
    int server_fd, new_socket, request_count = 0;
    struct sockaddr_in address; // Structure to hold the server's address
    int opt = 1;                // For setsockopt
    int addrlen = sizeof(address);
    
    // Step 1: Creating the socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Step 2: Attaching the socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Step 3: Defining the server address
    address.sin_family = AF_INET;           // IPv4
    address.sin_addr.s_addr = INADDR_ANY;  // Any incoming address
    address.sin_port = htons(PORT);         // Specify port
       
    // Step 4: Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Step 5: Listening for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    // Step 6: Accepting incoming connections
    while (1) {
        // The mathematical limit of requests
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        // Increment request count for each accepted connection
        request_count++;

        // Step 7: Craft response based on the request count
        char* response = respond(request_count);
        if (response != NULL) {
            // Step 8: Send response to the client
            write(new_socket, response, strlen(response));
            free(response);
        }

        // Step 9: Close the socket for this connection
        close(new_socket);
    }

    return 0;
}