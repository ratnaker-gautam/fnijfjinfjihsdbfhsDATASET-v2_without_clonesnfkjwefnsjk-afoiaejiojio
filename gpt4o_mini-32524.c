//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Donald Knuth
#include <stdio.h>          // For standard input and output functions
#include <stdlib.h>         // For memory allocation and process control
#include <string.h>         // For string manipulation functions
#include <unistd.h>         // For standard symbolic constants and types
#include <sys/socket.h>     // For socket functions
#include <netinet/in.h>     // For sockaddr_in structure and Internet addresses
#include <arpa/inet.h>      // For inet_ntoa function
#include <fcntl.h>          // For file control options

#define PORT 8080           // Port number for the web server
#define BUFFER_SIZE 1024    // Size of the buffer
#define HTML_RESPONSE "<html><body><h1>Hello, World!</h1></body></html>"

// Function prototypes
void start_server();
void handle_client(int client_socket);

// The magic begins in the main function
int main() {
    start_server();       // Initiate the web server
    return 0;            // End of program, returning control to the system
}

// Function to start the server
void start_server() {
    int server_socket, client_socket; // Socket file descriptors
    struct sockaddr_in server_addr, client_addr; // Structures to hold address information
    socklen_t addr_len = sizeof(client_addr); // Length of address

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");  // Error handling
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on any available interface
    server_addr.sin_port = htons(PORT); // Convert port to network byte order

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");  // Error handling
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed"); // Error handling
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Ready to accept connections
    printf("Server is running on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed"); // Error handling
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        printf("Connected to %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        handle_client(client_socket); // Handle the request from the client
        close(client_socket); // Close client socket after handling
    }

    // Closing the server socket (never reached in normal operation)
    close(server_socket);
}

// Function to handle a client request
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0}; // Buffer to hold data
    read(client_socket, buffer, BUFFER_SIZE); // Read client request
    printf("Received request:\n%s\n", buffer); // Debug output

    // Prepare a simple HTTP response
    char response[BUFFER_SIZE] = {0}; // Buffer to hold the response
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Length: %ld\r\nContent-Type: text/html\r\n\r\n%s",
            strlen(HTML_RESPONSE), HTML_RESPONSE);

    // Send the response back to the client
    write(client_socket, response, strlen(response)); // Send the HTTP response
    printf("Response sent to client.\n"); // Debug output
}