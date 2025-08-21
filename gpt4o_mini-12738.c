//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

// Function to handle the detective's inquiries and return appropriate responses
void handle_inquiry(const char *inquiry, char *response) {
    if (strcmp(inquiry, "Who is the killer?") == 0) {
        strcpy(response, "The answer lies in the shadows, it is none other than the enigmatic Mr. X.");
    } else if (strcmp(inquiry, "What was the motive?") == 0) {
        strcpy(response, "Greed and revenge, a dangerous combination indeed.");
    } else if (strcmp(inquiry, "Where is the crime scene?") == 0) {
        strcpy(response, "The old abandoned mansion on Baker Street, where secrets whisper.");
    } else if (strcmp(inquiry, "What was the weapon?") == 0) {
        strcpy(response, "A poisoned dagger, small but deadly, was used.");
    } else {
        strcpy(response, "Alas, I cannot provide an answer for such a query.");
    }
}

// Main function as the core of the detective's clever solution
int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE];

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port mentioned
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Define the type of socket created
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    // Waiting for a connection
    printf("Detective Sherlock Holmes's Inquiry Server is running...\n");
    printf("Waiting for a client to inquire...\n");
    
    if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Communication loop
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(client_fd, buffer, BUFFER_SIZE);

        if (bytes_read <= 0) {
            printf("Client disconnected or error while reading.\n");
            break;
        }

        printf("Client Inquiry: %s\n", buffer);
        handle_inquiry(buffer, response);
        printf("Detective's Response: %s\n", response);

        // Send the detective's response back to the client
        send(client_fd, response, strlen(response), 0);
    }

    // Closing the socket and exiting
    close(client_fd);
    close(server_fd);
    
    return 0;
}