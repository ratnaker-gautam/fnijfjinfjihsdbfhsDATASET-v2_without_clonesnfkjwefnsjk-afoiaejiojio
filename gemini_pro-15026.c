//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 100
#define MAX_MSG_LEN 1024

// Client structure
typedef struct client {
    int sockfd;
    char username[32];
    pthread_t thread;
} client_t;

// Global variables
client_t clients[MAX_CLIENTS];
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;
int num_clients = 0;

// Client thread function
void *client_thread(void *arg) {
    client_t *client = (client_t *)arg;
    char buffer[MAX_MSG_LEN];

    // Receive messages from the client
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(client->sockfd, buffer, sizeof(buffer), 0) <= 0) {
            break;
        }

        // Process the message
        if (strncmp(buffer, "/exit", 5) == 0) {
            break;
        } else if (strncmp(buffer, "/nick", 5) == 0) {
            // Change the client's username
            char new_username[32];
            sscanf(buffer, "/nick %s", new_username);
            strcpy(client->username, new_username);
        } else {
            // Send the message to all other clients
            pthread_mutex_lock(&clients_mutex);
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].sockfd != client->sockfd) {
                    send(clients[i].sockfd, buffer, strlen(buffer), 0);
                }
            }
            pthread_mutex_unlock(&clients_mutex);
        }
    }

    // Remove the client from the list of clients
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sockfd == client->sockfd) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    // Close the client's socket
    close(client->sockfd);

    return NULL;
}

int main(int argc, char **argv) {
    int server_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    // Create the server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("Error creating server socket");
        return EXIT_FAILURE;
    }

    // Set server socket options
    int opt = 1;
    if (setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Error setting socket options");
        return EXIT_FAILURE;
    }

    // Bind the server socket to an address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_sockfd, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Add the client to the list of clients
        pthread_mutex_lock(&clients_mutex);
        if (num_clients < MAX_CLIENTS) {
            clients[num_clients].sockfd = client_sockfd;
            strcpy(clients[num_clients].username, "Guest");
            pthread_create(&clients[num_clients].thread, NULL, client_thread, (void *)&clients[num_clients]);
            num_clients++;
        } else {
            // Send a message to the client indicating that the server is full
            char *msg = "Server is full, please try again later\n";
            send(client_sockfd, msg, strlen(msg), 0);
            close(client_sockfd);
        }
        pthread_mutex_unlock(&clients_mutex);
    }

    // Close the server socket
    close(server_sockfd);

    return EXIT_SUCCESS;
}