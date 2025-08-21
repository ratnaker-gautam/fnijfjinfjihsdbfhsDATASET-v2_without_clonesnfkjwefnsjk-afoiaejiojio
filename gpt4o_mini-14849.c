//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void die(const char *message) {
    perror(message);
    exit(1);
}

int main() {
    /* 
       In the realm of communication, 
       where ideas traverse the ether, 
       I present to you a creation: 
       A server to echo thy thoughts 
       sent forth by a curious client.
    */
    
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1, addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        die("Socket creation failed");
    }
    
    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        die("Set socket options failed");
    }
    
    // Defining the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        die("Bind failed");
    }
    
    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        die("Listen failed");
    }
    
    printf("Awaiting the presence of a client...\n");
    
    // Accepting a client connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        die("Accept failed");
    }
    
    printf("A curious client has connected!\n");

    // Communication with the client
    while (1) {
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread <= 0) {
            printf("The client has departed...\n");
            break;
        }

        printf("Received message: %s", buffer);
        send(new_socket, buffer, valread, 0);
        printf("Echoed back the message: %s\n", buffer);
        
        // Clearing the buffer for the next message
        memset(buffer, 0, BUFFER_SIZE);
    }
    
    // Closing the socket
    close(new_socket);
    close(server_fd);
    printf("Server has closed the connection gracefully.\n");
    
    return 0;
}