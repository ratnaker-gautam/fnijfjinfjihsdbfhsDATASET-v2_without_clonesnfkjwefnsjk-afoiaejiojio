//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

// Function to handle incoming messages from clients
void *handle_client(void *arg);

// Struct to hold client data
typedef struct {
    int socket;
    struct sockaddr_in address;
} client_t;

int clients[MAX_CLIENTS];

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Creating the server socket
    if((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configuring server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Binding the socket
    if(bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listening for clients
    if(listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started. Waiting for clients...\n");

    while(1) {
        // Accepting new clients
        if((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Adding client to the clients array
        for(int i = 0; i < MAX_CLIENTS; i++) {
            if(clients[i] == 0) {
                clients[i] = new_socket;
                pthread_t thread;
                if(pthread_create(&thread, NULL, handle_client, (void*)&clients[i]) != 0) {
                    perror("Thread creation failed");
                }
                break;
            }
        }
    }

    // Closing the server socket
    close(server_socket);
    return 0;
}

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int n;

    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        
        // Reading from client
        n = read(client_socket, buffer, BUFFER_SIZE);
        if(n <= 0) {
            perror("Client disconnected or error occurred");
            close(client_socket);
            break;
        }

        // Sending received message to all clients
        printf("Client says: %s", buffer);
        for(int i = 0; i < MAX_CLIENTS; i++) {
            if(clients[i] != 0 && clients[i] != client_socket) {
                write(clients[i], buffer, n);
            }
        }
    }

    // Removing client from the clients array
    for(int i = 0; i < MAX_CLIENTS; i++) {
        if(clients[i] == client_socket) {
            clients[i] = 0;
            break;
        }
    }
    return NULL;
}