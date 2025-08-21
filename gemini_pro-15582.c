//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

// Define the port number for the server
#define PORT 9000

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the structure of a client
typedef struct {
    int sockfd;
    struct sockaddr_in addr;
} client_t;

// Define the structure of a message
typedef struct {
    char *data;
    size_t len;
} message_t;

// Define the list of clients
client_t clients[MAX_CLIENTS];

// Define the mutex for the client list
pthread_mutex_t client_list_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable for the client list
pthread_cond_t client_list_cond = PTHREAD_COND_INITIALIZER;

// The server thread function
void *server_thread(void *arg) {
    // Get the server socket file descriptor
    int serverfd = *(int *)arg;

    // Listen for incoming connections
    while (1) {
        // Accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int clientfd = accept(serverfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (clientfd < 0) {
            perror("accept");
            continue;
        }

        // Add the client to the client list
        pthread_mutex_lock(&client_list_mutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == 0) {
                clients[i].sockfd = clientfd;
                clients[i].addr = client_addr;
                break;
            }
        }
        pthread_mutex_unlock(&client_list_mutex);

        // Signal that a new client has joined
        pthread_cond_signal(&client_list_cond);
    }

    // Close the server socket
    close(serverfd);

    return NULL;
}

// The client thread function
void *client_thread(void *arg) {
    // Get the client socket file descriptor
    int clientfd = *(int *)arg;

    // Receive messages from the server
    while (1) {
        // Receive a message
        message_t message;
        int n = recv(clientfd, &message, sizeof(message), 0);
        if (n <= 0) {
            perror("recv");
            break;
        }

        // Print the message
        printf("Received message: %s\n", message.data);
    }

    // Close the client socket
    close(clientfd);

    return NULL;
}

int main() {
    // Create the server socket
    int serverfd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverfd < 0) {
        perror("socket");
        return 1;
    }

    // Set the server socket to be reusable
    int reuseaddr = 1;
    if (setsockopt(serverfd, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr)) < 0) {
        perror("setsockopt");
        return 1;
    }

    // Bind the server socket to the port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(serverfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(serverfd, MAX_CLIENTS) < 0) {
        perror("listen");
        return 1;
    }

    // Create the server thread
    pthread_t server_thread_id;
    if (pthread_create(&server_thread_id, NULL, server_thread, &serverfd) != 0) {
        perror("pthread_create");
        return 1;
    }

    // Wait for a client to join
    pthread_mutex_lock(&client_list_mutex);
    while (clients[0].sockfd == 0) {
        pthread_cond_wait(&client_list_cond, &client_list_mutex);
    }
    pthread_mutex_unlock(&client_list_mutex);

    // Create the client thread
    pthread_t client_thread_id;
    if (pthread_create(&client_thread_id, NULL, client_thread, &clients[0].sockfd) != 0) {
        perror("pthread_create");
        return 1;
    }

    // Join the server thread
    if (pthread_join(server_thread_id, NULL) != 0) {
        perror("pthread_join");
        return 1;
    }

    // Join the client thread
    if (pthread_join(client_thread_id, NULL) != 0) {
        perror("pthread_join");
        return 1;
    }

    // Close the server socket
    close(serverfd);

    return 0;
}