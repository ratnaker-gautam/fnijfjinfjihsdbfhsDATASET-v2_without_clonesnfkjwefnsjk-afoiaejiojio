//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1, addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt failed");
    }

    // Set the properties of the sockaddr_in struct
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }
    
    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        error("listen failed");
    }
    
    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                                  (socklen_t*)&addrlen)) < 0) {
            error("accept failed");
        }

        // Receive data from the client
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread < 0) {
            error("read failed");
        }
        
        printf("Received: %s\n", buffer);
        
        // Echo back the received message
        send(new_socket, buffer, strlen(buffer), 0);
        printf("Echoed back: %s\n", buffer);
        
        // Clear the buffer for next iteration
        memset(buffer, 0, BUFFER_SIZE);
        close(new_socket); // Close the new socket
    }

    // Cleanup and close the server socket
    close(server_fd);
    return 0;
}

// Client Code (you could save this in a separate file)
void client() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *hello = "Hello from client";
    char buffer[BUFFER_SIZE] = {0};

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation error");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection failed");
    }

    // Send message to the server
    send(sock, hello, strlen(hello), 0);
    printf("Message sent: %s\n", hello);

    // Read the echoed message from server
    read(sock, buffer, BUFFER_SIZE);
    printf("Echo received: %s\n", buffer);

    // Close the socket
    close(sock);
}