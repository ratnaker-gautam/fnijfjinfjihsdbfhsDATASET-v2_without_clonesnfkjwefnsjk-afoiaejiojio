//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: inquisitive
#include <stdio.h>     // For input and output functions
#include <stdlib.h>    // For general purposes functions
#include <string.h>    // For string manipulation functions
#include <unistd.h>    // For close function
#include <arpa/inet.h> // For socket functions
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080      // What could be a better port for our web server?
#define BUFFER_SIZE 1024 // The size of our buffer for communication; is bigger always better?

// Function that crafts a basic HTML response
const char *http_response() {
    return "HTTP/1.1 200 OK\r\n" // Is this the proper response for our client?
           "Content-Type: text/html\r\n"
           "Content-Length: 65\r\n"
           "\r\n"
           "<html><body><h1>Welcome to My Simple Web Server!</h1></body></html>";
}

// A function that sets up and binds the server socket
int setup_server_socket() {
    int server_fd; // A file descriptor for our server socket
    struct sockaddr_in address; // A structure to hold information about internet socket addresses
    int opt = 1; // Option to reuse the port

    // Wondering if we can now create the socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed"); // What happens if we can't create a socket?
        exit(EXIT_FAILURE);
    }

    // What if we want to use the same port even after the server is stopped?
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Now, let’s set up the address struct
    address.sin_family = AF_INET; // Is this the correct address family?
    address.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP address
    address.sin_port = htons(PORT); // What does htons do here?

    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    
    return server_fd; // Are we ready to accept client connections?
}

int main() {
    int server_fd = setup_server_socket(); // Could this be the key to starting our server?
    int addrlen = sizeof(struct sockaddr_in);
    int new_socket;
    char buffer[BUFFER_SIZE]; // How much information can we store here?

    printf("Listening on port %d...\n", PORT); // Are we ready for requests?

    while (1) { // Will this loop ever end?
        // Accept a connection from a client
        new_socket = accept(server_fd, (struct sockaddr *)&(struct sockaddr_in){0}, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("accept failed"); // Wait, should we continue if accepting a connection fails?
            continue;
        }

        // Reset buffer for new request; how many bytes will we read?
        memset(buffer, 0, BUFFER_SIZE);

        // Read client request
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received request:\n%s\n", buffer);

        // Send response back to the client
        write(new_socket, http_response(), strlen(http_response())); // Did we hit the right notes here?
        printf("Response sent!\n"); // Have we satisfied our client's hunger for information?

        // Clean up and close the socket for this connection
        close(new_socket); // Why do we need to close the socket?
    }

    // Though we may never reach here, let’s close the server socket as well
    close(server_fd); // Can we ever 'close' this chapter?
    return 0; 
}