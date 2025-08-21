//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 100
#define MAX_THREADS 100

// Structure to hold client information
struct client_info {
    int sockfd;
    struct sockaddr_in addr;
    pthread_t thread_id;
};

// Array to hold client information
struct client_info clients[MAX_CLIENTS];

// Mutex to protect the client array
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to handle client connections
void *handle_client(void *arg) {
    struct client_info *client = (struct client_info *)arg;

    // Receive data from the client
    char buffer[1024];
    int n = recv(client->sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
        perror("recv");
        pthread_exit(NULL);
    }

    // Check if the message is spam
    int is_spam = 0;
    if (strstr(buffer, "Viagra") || strstr(buffer, "Cialis") || strstr(buffer, "cialis")) {
        is_spam = 1;
    }

    // Send the result back to the client
    n = send(client->sockfd, &is_spam, sizeof(is_spam), 0);
    if (n <= 0) {
        perror("send");
        pthread_exit(NULL);
    }

    // Close the client socket
    close(client->sockfd);

    // Free the client information
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sockfd == client->sockfd) {
            clients[i].sockfd = -1;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        int newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        // Find an empty slot in the client array
        pthread_mutex_lock(&clients_mutex);
        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == -1) {
                clients[i].sockfd = newsockfd;
                clients[i].addr = client_addr;
                break;
            }
        }
        pthread_mutex_unlock(&clients_mutex);

        // If no empty slot was found, close the new socket
        if (i == MAX_CLIENTS) {
            close(newsockfd);
            continue;
        }

        // Create a new thread to handle the client connection
        pthread_create(&clients[i].thread_id, NULL, handle_client, &clients[i]);
    }

    // Close the socket
    close(sockfd);

    return 0;
}