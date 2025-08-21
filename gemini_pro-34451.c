//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8090
#define MAX_CLIENTS 100

struct client_info {
    int sockfd;
    char name[50];
};

struct client_info clients[MAX_CLIENTS];
int num_clients = 0;
pthread_mutex_t lock;

void send_message_to_all(char *message) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < num_clients; i++) {
        send(clients[i].sockfd, message, strlen(message), 0);
    }
    pthread_mutex_unlock(&lock);
}

void *client_thread(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[512];

    // Receive the client's name
    recv(sockfd, buffer, 512, 0);
    strcpy(clients[num_clients].name, buffer);
    num_clients++;

    // Send a welcome message to the client
    char welcome_message[512];
    sprintf(welcome_message, "Welcome to the chat server, %s!", clients[num_clients - 1].name);
    send(sockfd, welcome_message, strlen(welcome_message), 0);

    // Receive and send messages from the client
    while (1) {
        memset(buffer, 0, 512);
        recv(sockfd, buffer, 512, 0);

        // Check if the client has disconnected
        if (strcmp(buffer, "/quit") == 0) {
            break;
        }

        // Send the message to all other clients
        char message[512];
        sprintf(message, "%s: %s", clients[num_clients - 1].name, buffer);
        send_message_to_all(message);
    }

    // Remove the client from the list of clients
    pthread_mutex_lock(&lock);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sockfd == sockfd) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }
    pthread_mutex_unlock(&lock);

    // Close the socket
    close(sockfd);

    return NULL;
}

int main() {
    int server_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(struct sockaddr_in);

    // Create the server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, addrlen) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for client connections
    if (listen(server_sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    // Initialize the mutex lock
    pthread_mutex_init(&lock, NULL);

    while (1) {
        // Accept a client connection
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &addrlen);
        if (client_sockfd == -1) {
            perror("accept");
            exit(1);
        }

        // Create a new thread for the client
        pthread_t client_thread_id;
        if (pthread_create(&client_thread_id, NULL, client_thread, &client_sockfd) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    // Close the server socket
    close(server_sockfd);

    return 0;
}