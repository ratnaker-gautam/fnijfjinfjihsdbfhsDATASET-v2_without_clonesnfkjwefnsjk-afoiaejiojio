//GEMINI-pro DATASET v1.0 Category: Networking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

// Define the port number that the server will listen on
#define PORT 8080

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the maximum size of a message that can be sent or received by a client
#define MAX_MESSAGE_SIZE 1024

// Create a struct to store the information about each client
typedef struct client_info {
    int socket_fd;
    char ip_address[INET_ADDRSTRLEN];
    char port[6];
    char username[32];
} client_info;

// Create an array to store the information about all the connected clients
client_info clients[MAX_CLIENTS];

// Create a mutex to protect the array of connected clients
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a function to handle client connections
void* handle_client(void* arg) {
    // Get the client information from the argument
    client_info* client = (client_info*)arg;

    // Send a welcome message to the client
    char welcome_message[] = "Welcome to the chat server!\n";
    send(client->socket_fd, welcome_message, strlen(welcome_message), 0);

    // Loop until the client disconnects
    while (1) {
        // Receive a message from the client
        char message[MAX_MESSAGE_SIZE];
        int message_size = recv(client->socket_fd, message, MAX_MESSAGE_SIZE, 0);

        // If the client has disconnected, break out of the loop
        if (message_size <= 0) {
            break;
        }

        // Print the message to the console
        printf("%s:%s %s", client->username, client->port, message);

        // Send the message to all the other connected clients
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket_fd != client->socket_fd && clients[i].socket_fd != -1) {
                send(clients[i].socket_fd, message, message_size, 0);
            }
        }
        pthread_mutex_unlock(&clients_mutex);
    }

    // Close the client's socket
    close(client->socket_fd);

    // Remove the client from the array of connected clients
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket_fd == client->socket_fd) {
            clients[i].socket_fd = -1;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    // Free the memory allocated for the client
    free(client);

    return NULL;
}

int main() {
    // Create a socket for the server to listen on
    int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options to allow the server to reuse the address and port
    int optval = 1;
    if (setsockopt(server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Initialize the array of connected clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i].socket_fd = -1;
    }

    // Loop forever, accepting new connections and handling them in separate threads
    while (1) {
        // Accept a new connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket_fd = accept(server_socket_fd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket_fd == -1) {
            perror("accept");
            continue;
        }

        // Get the client's IP address and port number
        char ip_address[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip_address, INET_ADDRSTRLEN);
        char port[6];
        sprintf(port, "%d", ntohs(client_addr.sin_port));

        // Prompt the client for a username
        char username[32];
        send(client_socket_fd, "Enter your username: ", 21, 0);
        int username_size = recv(client_socket_fd, username, 32, 0);
        if (username_size <= 0) {
            close(client_socket_fd);
            continue;
        }
        username[username_size - 1] = '\0';  // Remove the newline character from the username

        // Create a new client struct and add it to the array of connected clients
        client_info* client = malloc(sizeof(client_info));
        client->socket_fd = client_socket_fd;
        strcpy(client->ip_address, ip_address);
        strcpy(client->port, port);
        strcpy(client->username, username);
        pthread_mutex_lock(&clients_mutex);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket_fd == -1) {
                clients[i] = *client;
                break;
            }
        }
        pthread_mutex_unlock(&clients_mutex);

        // Create a new thread to handle the client
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void*)client);
    }

    // Close the server socket
    close(server_socket_fd);

    return EXIT_SUCCESS;
}