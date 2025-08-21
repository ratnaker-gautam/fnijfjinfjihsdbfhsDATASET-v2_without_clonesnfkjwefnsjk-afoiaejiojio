//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

// Global variables
int server_socket = -1;
int num_of_clients = 0;
struct sockaddr_in server_addr;
struct sockaddr_in *client_addr;

// Function to handle incoming connections
void handle_connections() {
    int new_socket;
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);

    while (1) {
        new_socket = accept(server_socket, (struct sockaddr *)&address, &addr_len);
        if (new_socket == -1) {
            perror("Error accepting connection");
            continue;
        }

        // Check if client is a spammer
        char message[1000];
        int num_of_spam_words = 0;
        if (read(new_socket, message, sizeof(message)) == -1) {
            perror("Error reading message");
            close(new_socket);
            continue;
        }

        // Check for spam words
        int i;
        for (i = 0; i < sizeof(message) / sizeof(message[0]); i++) {
            if (strstr(message, "spam")!= NULL) {
                num_of_spam_words++;
            }
        }

        // If more than 5 spam words, drop connection
        if (num_of_spam_words > 5) {
            close(new_socket);
            continue;
        }

        // Send response
        if (write(new_socket, "Welcome to the server!", sizeof("Welcome to the server!") - 1) == -1) {
            perror("Error writing to socket");
            close(new_socket);
            continue;
        }
        close(new_socket);
        num_of_clients++;
    }
}

// Function to start server
void start_server() {
    // Initialize server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up server address
    memset((char *)&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Start listening for connections
    if (listen(server_socket, 5) == -1) {
        perror("Error listening on socket");
        exit(1);
    }

    // Start thread to handle connections
    pthread_t thread;
    pthread_create(&thread, NULL, handle_connections, NULL);
    printf("Server started. Listening on port 8080.\n");

    // Keep listening for connections until program is terminated
    while (1) {
        sleep(1);
    }
}

// Function to stop server
void stop_server() {
    // Close socket and exit program
    close(server_socket);
    exit(0);
}

// Main function
int main() {
    start_server();
    return 0;
}