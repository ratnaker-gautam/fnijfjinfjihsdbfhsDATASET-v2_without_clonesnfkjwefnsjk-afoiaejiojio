//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

#define MAX_CLIENTS 100
#define MAX_USERNAME_LEN 20

typedef struct client_info {
    int sockfd;
    char username[MAX_USERNAME_LEN];
    pthread_t thread;
} client_info_t;

client_info_t clients[MAX_CLIENTS];
pthread_mutex_t clients_lock = PTHREAD_MUTEX_INITIALIZER;

void handle_client(void *arg);
void send_message_to_all(char *message, int sender);

int main() {
    int server_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    int reuseaddr = 1;

    // Create the server socket
    if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() failed");
        return 1;
    }

    // Allow the server socket to reuse its port
    if (setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr)) < 0) {
        perror("setsockopt() failed");
        return 1;
    }

    // Initialize the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(4242);

    // Bind the server socket to the address
    if (bind(server_sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_sockfd, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        return 1;
    }

    while (1) {
        // Accept an incoming connection
        client_addr_len = sizeof(client_addr);
        if ((client_sockfd = accept(server_sockfd, (struct sockaddr *) &client_addr, &client_addr_len)) < 0) {
            perror("accept() failed");
            continue;
        }

        // Find an empty client slot
        pthread_mutex_lock(&clients_lock);
        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == -1) {
                clients[i].sockfd = client_sockfd;
                strcpy(clients[i].username, "Anonymous");
                break;
            }
        }
        pthread_mutex_unlock(&clients_lock);

        if (i == MAX_CLIENTS) {
            // No empty slots available, send an error message to the client and close the connection
            char *error_message = "Server is full, please try again later.\n";
            if (send(client_sockfd, error_message, strlen(error_message), 0) < 0) {
                perror("send() failed");
            }
            close(client_sockfd);
            continue;
        }

        // Create a new thread to handle the client
        if (pthread_create(&clients[i].thread, NULL, (void *(*)(void *)) handle_client, (void *) &clients[i]) != 0) {
            perror("pthread_create() failed");
            close(client_sockfd);
            continue;
        }
    }

    // Close the server socket
    close(server_sockfd);

    return 0;
}

void handle_client(void *arg) {
    client_info_t *client = (client_info_t *) arg;
    char buffer[256];
    int bytes_received;

    // Send a welcome message to the client
    char *welcome_message = "Welcome to the chat server!\n";
    if (send(client->sockfd, welcome_message, strlen(welcome_message), 0) < 0) {
        perror("send() failed");
        pthread_exit(NULL);
    }

    // Receive the client's username
    if ((bytes_received = recv(client->sockfd, buffer, sizeof(buffer), 0)) < 0) {
        perror("recv() failed");
        pthread_exit(NULL);
    }
    buffer[bytes_received] = '\0';
    strcpy(client->username, buffer);

    // Send a message to all other clients that a new client has joined
    send_message_to_all(client->username, client->sockfd);

    // Receive messages from the client until they disconnect
    while ((bytes_received = recv(client->sockfd, buffer, sizeof(buffer), 0)) > 0) {
        buffer[bytes_received] = '\0';

        // Check if the client wants to change their username
        if (strcmp(buffer, "/username") == 0) {
            if ((bytes_received = recv(client->sockfd, buffer, sizeof(buffer), 0)) < 0) {
                perror("recv() failed");
                pthread_exit(NULL);
            }
            buffer[bytes_received] = '\0';
            strcpy(client->username, buffer);
            send_message_to_all("has changed their username to ", client->sockfd);
            continue;
        }

        // Send the message to all other clients
        send_message_to_all(client->username, client->sockfd);
    }

    // If the client disconnected, send a message to all other clients
    send_message_to_all("has disconnected", client->sockfd);

    // Close the client's socket
    close(client->sockfd);

    // Mark the client's slot as empty
    pthread_mutex_lock(&clients_lock);
    client->sockfd = -1;
    pthread_mutex_unlock(&clients_lock);

    // Exit the thread
    pthread_exit(NULL);
}

void send_message_to_all(char *message, int sender) {
    int i;
    char buffer[256];

    // Construct the message to send
    sprintf(buffer, "%s: %s", sender > 0 ? clients[sender].username : "Server", message);

    // Send the message to all other clients
    pthread_mutex_lock(&clients_lock);
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].sockfd != -1 && clients[i].sockfd != sender) {
            if (send(clients[i].sockfd, buffer, strlen(buffer), 0) < 0) {
                perror("send() failed");
            }
        }
    }
    pthread_mutex_unlock(&clients_lock);
}