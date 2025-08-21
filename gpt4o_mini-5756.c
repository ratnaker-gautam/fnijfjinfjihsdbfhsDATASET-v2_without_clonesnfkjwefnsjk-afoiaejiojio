//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 4040
#define BUFFER_SIZE 256
#define MAX_CONNECTIONS 5

void log_message(const char *message) {
    FILE *logfile = fopen("cyberpunk_log.txt", "a");
    if (logfile) {
        time_t now = time(NULL);
        fprintf(logfile, "[%s] %s\n", ctime(&now), message);
        fclose(logfile);
    }
}

void neon_effect(const char* text) {
    printf("\033[1;36m%s\033[0m\n", text); // Cyan color for "neon" effect
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int opt = 1;
    socklen_t addrlen = sizeof(client_addr);

    // Clean the terminal for dramatic effect
    printf("\033[H\033[J");

    neon_effect("Welcome to the Neon City TCP Server! Waiting for users...");
    
    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        log_message("Socket creation failed.");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Failed to set socket options");
        log_message("Failed to set socket options.");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        log_message("Socket binding failed.");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        log_message("Listening failed.");
        exit(EXIT_FAILURE);
    }

    // Infinite loop to accept and manage clients
    while (1) {
        neon_effect("Awaiting cybernetic enhancements from users...");
        
        if ((client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addrlen)) < 0) {
            perror("Accept failed");
            log_message("Client acceptance failed.");
            continue;
        }

        neon_effect("New user connected with a neural link!");
        log_message("New user connected.");

        // Clear buffer and receive data from the client
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = read(client_fd, buffer, BUFFER_SIZE);
        if (bytes_received < 0) {
            perror("Read failed");
            log_message("Reading from client failed.");
            close(client_fd);
            continue;
        }
        
        // Process the received message from the user
        neon_effect("Received message:");
        printf("%s\n", buffer);

        // Respond to the client
        char response[] = "Your message has been processed by the Quantum AI.";
        write(client_fd, response, strlen(response));
        
        neon_effect("Sending response to the user...");
        log_message("Response sent back to user.");

        // Close the client socket
        close(client_fd);
    }

    // Close the server socket (though this line will never be reached in the current loop)
    close(server_fd);
    return 0;
}