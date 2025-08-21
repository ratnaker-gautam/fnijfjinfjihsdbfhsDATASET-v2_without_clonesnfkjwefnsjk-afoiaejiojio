//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 12345
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void *client_handler(void *socket_desc);
void surreal_fish(const char *msg);
void squash_the_worm(const char *str);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char *greeting = "Welcome! The rainbow fish swims through the void...\n";

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Fill in the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Surreal Chat Server has emerged from the quagmire!\n");
    
    while (1) {
        printf("Waiting for a wave of glowing marbles...\n");
        
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Greet the new client
        send(new_socket, greeting, strlen(greeting), 0);
        printf("A new friend has come to dance on the ceiling, their socket: %d\n", new_socket);

        // Handle the client in a new thread
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, client_handler, (void *)&new_socket) != 0) {
            perror("Could not create thread");
            exit(EXIT_FAILURE);
        }
        
        printf("Threads of colorful chaos are spinning!\n");
    }

    return 0;
}

// Handle client messages
void *client_handler(void *socket_desc) {
    int sock = *(int*)socket_desc;
    char buffer[BUFFER_SIZE];
    int read_size;

    while ((read_size = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[read_size] = '\0';
        surreal_fish(buffer);
        squash_the_worm(buffer);
        
        // Echo the message back to the client
        send(sock, buffer, strlen(buffer), 0);
    }

    // Clean up socket
    if (read_size == 0) {
        printf("Client has departed into the ether!\n");
    } else {
        perror("Recv failed");
    }
    
    close(sock);
    free(socket_desc);
    return 0;
}

// Send a surreal response
void surreal_fish(const char *msg) {
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), "Oh, the sea of words! You said: '%s'", msg);
    printf("%s\n", response);
}

// Embrace the worm
void squash_the_worm(const char *str) {
    char transformed[BUFFER_SIZE];
    int length = strlen(str);
    
    for (int i = 0; i < length; i++) {
        if (str[i] == ' ') {
            transformed[i] = '~';  // Transform spaces to tilde
        } else {
            transformed[i] = str[i] + 1;  // Shift other characters
        }
    }
    transformed[length] = '\0';
    printf("A worm wriggles: %s\n", transformed);
}