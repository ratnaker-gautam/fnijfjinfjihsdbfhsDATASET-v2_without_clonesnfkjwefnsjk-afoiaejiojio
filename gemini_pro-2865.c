//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum number of clients that the server can handle
#define MAX_CLIENTS 100

// Define the maximum size of a message that a client can send
#define MAX_MESSAGE_SIZE 1024

// Define the structure of a client
typedef struct client {
    int sockfd;
    char username[50];
    pthread_t thread;
} client;

// Define the array of clients
client clients[MAX_CLIENTS];

// Define the mutex lock for the array of clients
pthread_mutex_t clients_lock = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable for the array of clients
pthread_cond_t clients_cond = PTHREAD_COND_INITIALIZER;

// Define the function that will handle the client's thread
void *handle_client(void *arg) {
    // Get the client's socket file descriptor
    int sockfd = *(int *)arg;

    // Get the client's username
    char username[50];
    recv(sockfd, username, sizeof(username), 0);

    // Welcome the client to the chat server
    char welcome_message[] = "Welcome to the chat server!\n";
    send(sockfd, welcome_message, strlen(welcome_message), 0);

    // Loop until the client disconnects
    while (1) {
        // Receive a message from the client
        char message[MAX_MESSAGE_SIZE];
        int message_size = recv(sockfd, message, sizeof(message), 0);

        // If the client disconnected, break out of the loop
        if (message_size == 0) {
            break;
        }

        // Print the message to the server console
        printf("%s: %s", username, message);

        // Send the message to all other clients
        pthread_mutex_lock(&clients_lock);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd != sockfd) {
                send(clients[i].sockfd, message, message_size, 0);
            }
        }
        pthread_mutex_unlock(&clients_lock);
    }

    // Close the client's socket file descriptor
    close(sockfd);

    // Remove the client from the array of clients
    pthread_mutex_lock(&clients_lock);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sockfd == sockfd) {
            clients[i].sockfd = -1;
            strcpy(clients[i].username, "");
            break;
        }
    }
    pthread_mutex_unlock(&clients_lock);

    // Signal the condition variable to wake up the main thread
    pthread_cond_signal(&clients_cond);

    // Return NULL to indicate that the thread has terminated
    return NULL;
}

int main() {
    // Create a socket for the server
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket to be reusable
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main loop: accept new connections and create threads to handle them
    while (1) {
        // Accept a new connection
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd == -1) {
            perror("accept");
            continue;
        }

        // Find an empty slot in the array of clients
        int empty_slot = -1;
        pthread_mutex_lock(&clients_lock);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == -1) {
                empty_slot = i;
                break;
            }
        }
        pthread_mutex_unlock(&clients_lock);

        // If there is no empty slot, wait for one to become available
        if (empty_slot == -1) {
            pthread_cond_wait(&clients_cond, &clients_lock);
            empty_slot = -1;
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].sockfd == -1) {
                    empty_slot = i;
                    break;
                }
            }
        }

        // Add the new client to the array of clients
        clients[empty_slot].sockfd = newsockfd;

        // Create a thread to handle the client
        pthread_create(&clients[empty_slot].thread, NULL, handle_client, &newsockfd);
    }

    // Close the server socket
    close(sockfd);

    // Return EXIT_SUCCESS to indicate that the program terminated successfully
    return EXIT_SUCCESS;
}