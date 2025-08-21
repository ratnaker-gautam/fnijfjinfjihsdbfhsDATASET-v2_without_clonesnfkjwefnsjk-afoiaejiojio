//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

// Structure to hold client information including username
typedef struct {
    int sockfd;
    char username[20];
} Client;

// List of clients
Client clients[MAX_CLIENTS];
int client_count = 0;

// Function declarations
void *handle_client(void *arg);
void broadcast_message(char *message, int exclude_sockfd);
void add_client(int sockfd, char *username);
void remove_client(int sockfd);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("👻 Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("🧙‍♂️ Failed to set socket options");
        exit(EXIT_FAILURE);
    }
    
    // Set the address parameters
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("👀 Binding failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("😱 Listening failed");
        exit(EXIT_FAILURE);
    }
    
    printf("🎉 Chat Server is running on port %d. Join the hilarity! 🎉\n", PORT);

    while (1) {
        // Accept incoming connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("😵 Error accepting connection");
            continue;
        }

        char username[20];
        recv(new_socket, username, sizeof(username), 0);
        username[strcspn(username, "\n")] = 0; // Trim newline char
        printf("😄 %s has joined the chat! 🎊\n", username);
        
        add_client(new_socket, username);

        // Create a thread to handle the new client
        pthread_t tid;
        if (pthread_create(&tid, NULL, handle_client, (void *)&new_socket) != 0) {
            perror("👷‍♂️ Thread creation failed");
        }
    }

    return 0;
}

void *handle_client(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int read_size;

    while ((read_size = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate the message
        printf("💬 Message received: %s\n", buffer);
        broadcast_message(buffer, sockfd);
    }

    if (read_size <= 0) {
        printf("😢 A client has disconnected.\n");
        remove_client(sockfd);
        close(sockfd);
    }

    return NULL;
}

void broadcast_message(char *message, int exclude_sockfd) {
    for (int i = 0; i < client_count; i++) {
        // Avoid sending the message to the client who sent it
        if (clients[i].sockfd != exclude_sockfd) {
            send(clients[i].sockfd, message, strlen(message), 0);
        }
    }
}

void add_client(int sockfd, char *username) {
    if (client_count < MAX_CLIENTS) {
        clients[client_count].sockfd = sockfd;
        strncpy(clients[client_count].username, username, sizeof(clients[client_count].username));
        client_count++;
    } else {
        printf("👥 Sorry, chat room is full! Can't accommodate more jokesters!\n");
        close(sockfd);
    }
}

void remove_client(int sockfd) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i].sockfd == sockfd) {
            for (int j = i; j < client_count - 1; j++) {
                clients[j] = clients[j + 1];
            }
            client_count--;
            break;
        }
    }
    printf("🔒 A user has left the chat. Oh no, we shall miss their puns!\n");
}