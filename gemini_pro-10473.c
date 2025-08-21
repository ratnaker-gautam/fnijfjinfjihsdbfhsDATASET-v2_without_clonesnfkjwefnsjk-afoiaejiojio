//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <signal.h>

#define PORT 8080
#define MAX_CONNECTIONS 10

// Data structure to store client information
struct client {
    int sockfd;
    struct sockaddr_in addr;
    char *username;
};

// Array of clients
struct client clients[MAX_CONNECTIONS];

// Mutex to protect the client array
pthread_mutex_t client_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to handle client connections
void *handle_client(void *arg) {
    // Get the client information
    struct client *client = (struct client *)arg;

    // Send a welcome message to the client
    char *welcome_msg = "Welcome to the chat server!\n";
    send(client->sockfd, welcome_msg, strlen(welcome_msg), 0);

    // Loop to handle client messages
    while (1) {
        // Receive a message from the client
        char buf[512];
        int len = recv(client->sockfd, buf, sizeof(buf), 0);
        if (len <= 0) {
            // Client has disconnected
            break;
        }

        // Parse the message
        char *cmd = strtok(buf, " ");
        char *args = strtok(NULL, "\n");

        // Handle the command
        if (strcmp(cmd, "username") == 0) {
            // Set the client's username
            client->username = strdup(args);
            printf("Client %s has set their username to %s\n", inet_ntoa(client->addr.sin_addr), client->username);
        } else if (strcmp(cmd, "msg") == 0) {
            // Send a message to all other clients
            char msg[512];
            snprintf(msg, sizeof(msg), "%s: %s", client->username, args);
            pthread_mutex_lock(&client_mutex);
            for (int i = 0; i < MAX_CONNECTIONS; i++) {
                if (clients[i].sockfd != -1 && clients[i].sockfd != client->sockfd) {
                    send(clients[i].sockfd, msg, strlen(msg), 0);
                }
            }
            pthread_mutex_unlock(&client_mutex);
        } else if (strcmp(cmd, "quit") == 0) {
            // Client has requested to quit
            break;
        } else {
            // Unknown command
            char *error_msg = "Unknown command\n";
            send(client->sockfd, error_msg, strlen(error_msg), 0);
        }
    }

    // Close the client's socket
    close(client->sockfd);

    // Remove the client from the client array
    pthread_mutex_lock(&client_mutex);
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (clients[i].sockfd == client->sockfd) {
            clients[i].sockfd = -1;
            break;
        }
    }
    pthread_mutex_unlock(&client_mutex);

    // Free the client's username
    free(client->username);

    // Free the client structure
    free(client);

    return NULL;
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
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

    // Listen for connections
    if (listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main loop to handle connections
    while (1) {
        // Accept a connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Create a new client structure
        struct client *client = malloc(sizeof(struct client));
        client->sockfd = client_sockfd;
        client->addr = client_addr;
        client->username = NULL;

        // Add the client to the client array
        pthread_mutex_lock(&client_mutex);
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (clients[i].sockfd == -1) {
                clients[i] = *client;
                break;
            }
        }
        pthread_mutex_unlock(&client_mutex);

        // Create a new thread to handle the client
        pthread_t thread;
        if (pthread_create(&thread, NULL, handle_client, (void *)client) != 0) {
            perror("pthread_create");
            continue;
        }
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}