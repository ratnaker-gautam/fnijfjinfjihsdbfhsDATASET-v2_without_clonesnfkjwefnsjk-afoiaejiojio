//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void deduce(char *clue, char *response) {
    // Sherlock's keen deductions based on clues
    if (strstr(clue, "murder")) {
        strcpy(response, "A curious case of murder indeed! We must interrogate the suspects.");
    } else if (strstr(clue, "theft")) {
        strcpy(response, "Ah! A theft, classic. We should inspect the crime scene for fingerprints.");
    } else if (strstr(clue, "gold")) {
        strcpy(response, "Gold, you say? A strong motive for many. Follow the money.");
    } else if (strstr(clue, "letter")) {
        strcpy(response, "A letter? Perhaps it contains secrets missing from the puzzle.");
    } else {
        strcpy(response, "Fascinating. But I require more information, my dear Watson.");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE] = "Sherlock Holmes is listening...";

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Binding the socket to the port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Sherlock Holmes is on the case! Waiting for clues...\n");

    while (1) {
        // Accepting a new socket
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the clue from the client
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received clue: %s\n", buffer);

        // Sherlock makes a deduction
        deduce(buffer, response);
        printf("Sherlock's deduction: %s\n", response);
        
        // Send back the deduction to client
        send(new_socket, response, strlen(response), 0);
        printf("Deduction sent to the client.\n");
        
        // Clean the buffer
        memset(buffer, 0, BUFFER_SIZE);
        memset(response, 0, BUFFER_SIZE);
        
        // Close the socket
        close(new_socket);
    }
    
    // Close the server socket (not reached in this example)
    close(server_fd);
    return 0;
}