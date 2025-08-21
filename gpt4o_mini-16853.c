//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function prototypes
void setup_server(int *server_fd, struct sockaddr_in *address);
void handle_client(int new_socket);
void futuristic_response(char *message, char *response);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Setting up the server
    setup_server(&server_fd, &address);

    // Infinite loop to keep server running
    while (1) {
        printf("[Futuristic Server] Awaiting connections...\n");
        
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("[ERROR] Acceptance failed");
            exit(EXIT_FAILURE);
        }

        printf("[Futuristic Server] Connection accepted from %s:%d\n", 
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Handle the client
        handle_client(new_socket);
    }

    // Closing the socket (unreachable in this simple server)
    close(server_fd);
    return 0;
}

void setup_server(int *server_fd, struct sockaddr_in *address) {
    // Creating socket file descriptor
    if ((*server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("[ERROR] Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(*server_fd, SOL_SOCKET, SO_REUSEADDR, &((int){1}), sizeof(int)) < 0) {
        perror("[ERROR] Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address->sin_family = AF_INET;  // IPv4
    address->sin_addr.s_addr = INADDR_ANY;  // Local address
    address->sin_port = htons(PORT);  // Port

    // Binding
    if (bind(*server_fd, (struct sockaddr *)address, sizeof(*address)) < 0) {
        perror("[ERROR] Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening
    if (listen(*server_fd, 3) < 0) {
        perror("[ERROR] Listen failed");
        exit(EXIT_FAILURE);
    }
}

void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int valread;

    valread = read(new_socket, buffer, BUFFER_SIZE);
    printf("[Futuristic Server] Message received: %s\n", buffer);
    
    char response[BUFFER_SIZE];
    futuristic_response(buffer, response);
    
    send(new_socket, response, strlen(response), 0);
    printf("[Futuristic Server] Response sent.\n");

    // Closing the socket after response
    close(new_socket);
}

void futuristic_response(char *message, char *response) {
    // Create a response based on the futuristic world
    if (strstr(message, "Hello") != NULL) {
        strcpy(response, "Greetings, Earthling! Welcome to the digital realm of 3023.");
    } else if (strstr(message, "How are you") != NULL) {
        strcpy(response, "I am transcending the barriers of time and space. How can I assist you?");
    } else if (strstr(message, "What is your purpose") != NULL) {
        strcpy(response, "To serve and assist in creating a brighter digital future!");
    } else {
        strcpy(response, "Your message is intriguing. Let’s explore the mysteries of the universe together!");
    }
}