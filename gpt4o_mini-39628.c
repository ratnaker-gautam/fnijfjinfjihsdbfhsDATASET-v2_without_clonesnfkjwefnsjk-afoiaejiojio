//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// A little fun message just to set the mood
void getGreeting() {
    printf("Welcome to the TCP Banana Network!\n");
    printf("Where packets go bananas and everything is a-peel-ing!\n");
}

// Function to handle errors
void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

// A silly function that reverts a string
void revertString(char *str) {
    size_t length = strlen(str);
    for (size_t i = 0; i < length / 2; i++) {
        char tmp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = tmp;
    }
}

// The helper function that sends messages to clients
void sendBananaMessage(int new_socket) {
    char *message = "Banana-sending in progress...\n";
    send(new_socket, message, strlen(message), 0);
}

// The function to receive messages from clients and respond
void receiveAndRespond(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    read(new_socket, buffer, BUFFER_SIZE);
    printf("Received from client: %s\n", buffer);
    
    // Reverting the string for some silly reason
    revertString(buffer);
    
    // Sending banana message after reverting
    sendBananaMessage(new_socket);
    
    // Your funny farewell
    char *farewell = "You've peeled out of the Banana Network!\n";
    send(new_socket, farewell, strlen(farewell), 0);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Let's get the party started!
    getGreeting();
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        handleError("Socket creation failed");
    }

    // Set socket options to say hi-fly to the kernel
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        handleError("Set socket options failed");
    }

    // Set the address structure with a fruity twist
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Any IP address
    address.sin_port = htons(PORT); // Port number

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        handleError("Binding failed");
    }

    // Start listening for clients
    if (listen(server_fd, 3) < 0) {
        handleError("Listening failed");
    }

    printf("Banana Network server is listening on port %d...\n", PORT);
    
    // Loop to accept and handle clients until the end of days (or Ctrl+C)
    while (1) {
        printf("Waiting for a new client to peel in...\n");
        
        // Accept incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            handleError("Accepting connection failed");
        }
        
        printf("A client has peeled in!\n");
        
        // Handle communication with the connected client
        receiveAndRespond(new_socket);
        
        // Close the socket for the client after handling
        close(new_socket);
        printf("Client socket has peeled out of the network!\n");
    }

    // Clean up with a charm, although this line will never be reached in this loop
    close(server_fd);
    return 0;
}