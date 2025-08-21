//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 256
#define NUM_MESSAGES 5

char *messages[NUM_MESSAGES] = {
    "A curious crab scuttled across the beach.",
    "Seagulls danced in the sky, calling to one another.",
    "A treasure chest was found buried in the sand!",
    "The sunset painted the horizon with golden hues.",
    "A dolphin leapt gracefully through the waves."
};

// Function to send a random message in a bottle
void send_message(int client_socket) {
    srand(time(NULL)); // Random seed
    int message_idx = rand() % NUM_MESSAGES; // Random index

    // Extract message, format and send
    char message[BUF_SIZE];
    snprintf(message, sizeof(message), "Message in a Bottle: %s", messages[message_idx]);
    send(client_socket, message, strlen(message), 0);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Define the server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is running and waiting for clients... 🏖️\n");

    while (1) {
        // Accept a client connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected! 🧜\n");
        send_message(client_socket);
        printf("Sent a bottled message to the client! 📝\n");
        
        close(client_socket); // Close the client socket
    }

    close(server_fd); // Close server socket (never reached in this example)
    return 0;
}