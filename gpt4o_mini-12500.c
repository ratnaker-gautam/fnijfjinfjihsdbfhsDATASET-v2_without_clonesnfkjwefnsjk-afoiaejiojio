//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_HEADER "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define HTML_CONTENT "<html><body><h1>Welcome to My Simple Web Server!</h1><p>This is a sample response from the server.</p></body></html>"

// Function to create a socket and bind it
int create_server_socket() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Define the address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Listening on port %d...\n", PORT);
    return server_fd;
}

// Function to handle incoming requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    
    // Reading the client's request
    read(client_socket, buffer, BUFFER_SIZE);
    printf("Received request:\n%s\n", buffer);
    
    // Sending the response
    write(client_socket, RESPONSE_HEADER, strlen(RESPONSE_HEADER));
    write(client_socket, HTML_CONTENT, strlen(HTML_CONTENT));
    
    // Closing the socket
    close(client_socket);
    printf("Response sent. Client connection closed.\n");
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    
    server_fd = create_server_socket();
    
    while (1) {
        // Accepting incoming connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        
        printf("New connection established!\n");
        handle_client(client_socket);
    }
    
    return 0;
}