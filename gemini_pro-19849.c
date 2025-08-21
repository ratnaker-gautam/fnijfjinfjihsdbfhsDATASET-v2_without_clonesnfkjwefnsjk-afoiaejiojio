//GEMINI-pro DATASET v1.0 Category: Networking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// The maximum number of clients that can be connected at any time
#define MAX_CLIENTS 10

// The port number to listen on
#define PORT 8080

// The structure of a client
typedef struct {
    int sockfd;
    char *username;
    char *password;
    int is_authenticated;
} client_t;

// The list of clients
client_t clients[MAX_CLIENTS];

// The mutex to protect the list of clients
pthread_mutex_t clients_mutex;

// The function to handle a new client
void *handle_client(void *arg) {
    int sockfd = *(int *)arg;
    free(arg);

    // Get the client's username and password
    char username[256];
    char password[256];
    recv(sockfd, username, sizeof(username), 0);
    recv(sockfd, password, sizeof(password), 0);

    // Check if the client is authenticated
    int is_authenticated = 0;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sockfd == sockfd && strcmp(clients[i].username, username) == 0 && strcmp(clients[i].password, password) == 0) {
            is_authenticated = 1;
            break;
        }
    }

    // Send a message to the client to let them know if they are authenticated
    send(sockfd, &is_authenticated, sizeof(is_authenticated), 0);

    // If the client is not authenticated, close the connection
    if (!is_authenticated) {
        close(sockfd);
        return NULL;
    }

    // Otherwise, keep the connection open and listen for messages from the client
    while (1) {
        // Receive a message from the client
        char message[256];
        recv(sockfd, message, sizeof(message), 0);

        // Check if the client has sent a blank message, which indicates that they want to close the connection
        if (strcmp(message, "") == 0) {
            break;
        }

        // Otherwise, send the message to all of the other clients
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd != sockfd) {
                send(clients[i].sockfd, message, sizeof(message), 0);
            }
        }
        pthread_mutex_unlock(&clients_mutex);
    }

    // Close the connection
    close(sockfd);

    return NULL;
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    // Initialize the list of clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i].sockfd = -1;
        clients[i].username = NULL;
        clients[i].password = NULL;
        clients[i].is_authenticated = 0;
    }

    // Create a mutex to protect the list of clients
    pthread_mutex_init(&clients_mutex, NULL);

    // Main loop
    while (1) {
        // Accept a new connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the client
        pthread_t thread;
        int *arg = malloc(sizeof(int));
        *arg = client_sockfd;
        if (pthread_create(&thread, NULL, handle_client, arg) != 0) {
            perror("pthread_create");
            close(client_sockfd);
            continue;
        }

        // Detach the thread so that it does not need to be joined
        pthread_detach(thread);
    }

    // Close the socket
    close(sockfd);

    // Destroy the mutex
    pthread_mutex_destroy(&clients_mutex);

    return 0;
}