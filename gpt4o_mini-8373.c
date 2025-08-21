//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define PORT 8080
#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

// Function declarations
void *handle_client(void *arg);
char* get_current_time();

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Specify server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);

    while(1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        
        printf("Connection accepted from %s:%d\n", 
            inet_ntoa(address.sin_addr), ntohs(address.sin_port));
        
        // Create a thread to handle the new client
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void*)(intptr_t)new_socket) != 0) {
            perror("Failed to create thread");
            close(new_socket);
        }
        pthread_detach(client_thread);  // Detach the thread to handle cleanup
    }

    close(server_fd);
    return 0;
}

// Function to handle client communication
void *handle_client(void *arg) {
    int socket = (intptr_t)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Received from client: %s", buffer);
        
        // Prepare the response with the current time
        char *time_str = get_current_time();
        char response[BUFFER_SIZE];
        snprintf(response, sizeof(response), "[%s] Server Echo: %s", time_str, buffer);
        free(time_str);
        
        // Send the response back to the client
        send(socket, response, strlen(response), 0);
    }

    // Handle read error or connection closure
    if (bytes_read == 0) {
        printf("Client disconnected.\n");
    } else {
        perror("Read error");
    }
    
    close(socket);
    return NULL;
}

// Helper function to get the current time as a string
char* get_current_time() {
    time_t rawtime;
    struct tm * timeinfo;
    char *time_str = malloc(20);

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(time_str, 20, "%Y-%m-%d %H:%M:%S", timeinfo);

    return time_str;
}