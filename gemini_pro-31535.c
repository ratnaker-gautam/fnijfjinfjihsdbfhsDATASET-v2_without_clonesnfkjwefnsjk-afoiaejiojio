//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Maximum number of clients
#define MAX_CLIENTS 10

// Maximum message length
#define MAX_MSG_LEN 1024

// Server port
#define PORT 8080

// Create a new socket
int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Bind the socket to a port
void bind_socket(int sockfd, int port) {
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket to port");
        exit(EXIT_FAILURE);
    }
}

// Listen for incoming connections
void listen_for_connections(int sockfd) {
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }
}

// Accept a new connection
int accept_connection(int sockfd) {
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr);
    int newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &len);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }
    return newsockfd;
}

// Send a message to a client
void send_message(int sockfd, char *msg) {
    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        perror("Error sending message");
        exit(EXIT_FAILURE);
    }
}

// Receive a message from a client
void receive_message(int sockfd, char *msg) {
    if (recv(sockfd, msg, MAX_MSG_LEN, 0) < 0) {
        perror("Error receiving message");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    // Create a new socket
    int sockfd = create_socket();

    // Bind the socket to a port
    bind_socket(sockfd, PORT);

    // Listen for incoming connections
    listen_for_connections(sockfd);

    // Array of client sockets
    int client_sockets[MAX_CLIENTS];

    // Initialize the client sockets
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = 0;
    }

    // Main loop
    while (1) {
        // Accept a new connection
        int newsockfd = accept_connection(sockfd);

        // Add the new socket to the array of client sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = newsockfd;
                break;
            }
        }

        // Send a welcome message to the new client
        char *welcome = "Welcome to the chat server!";
        send_message(newsockfd, welcome);

        // Broadcast the new client's arrival to all other clients
        char *announcement = "New client has joined the chat!";
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] != 0 && client_sockets[i] != newsockfd) {
                send_message(client_sockets[i], announcement);
            }
        }

        // Receive messages from the new client
        while (1) {
            char msg[MAX_MSG_LEN];
            receive_message(newsockfd, msg);

            // Broadcast the message to all other clients
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] != 0 && client_sockets[i] != newsockfd) {
                    send_message(client_sockets[i], msg);
                }
            }
        }

        // Remove the client socket from the array of client sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == newsockfd) {
                client_sockets[i] = 0;
                break;
            }
        }

        // Broadcast the client's departure to all other clients
        char *departure = "Client has left the chat!";
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] != 0) {
                send_message(client_sockets[i], departure);
            }
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}