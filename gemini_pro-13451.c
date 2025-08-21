//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

struct client {
    int sockfd;
    char name[MAX_MSG_SIZE];
};

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Could not create socket");
        return 1;
    }

    // Set up the socket address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("Could not bind socket");
        return 1;
    }

    // Listen for connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("Could not listen for connections");
        return 1;
    }

    // Accept connections
    struct client clients[MAX_CLIENTS];
    int num_clients = 0;
    while (1) {
        // Accept a connection
        int newsockfd = accept(sockfd, (struct sockaddr *) NULL, NULL);
        if (newsockfd == -1) {
            perror("Could not accept connection");
            continue;
        }

        // Add the new client to the list of clients
        clients[num_clients].sockfd = newsockfd;
        strcpy(clients[num_clients].name, "Anonymous");
        num_clients++;

        // Send a welcome message to the new client
        char welcome_msg[] = "Welcome to the chat server!\n";
        if (write(newsockfd, welcome_msg, strlen(welcome_msg)) == -1) {
            perror("Could not send welcome message");
            continue;
        }

        // Loop until the client disconnects
        while (1) {
            // Read a message from the client
            char msg[MAX_MSG_SIZE];
            int num_bytes = read(newsockfd, msg, MAX_MSG_SIZE);
            if (num_bytes == -1) {
                perror("Could not read message from client");
                break;
            } else if (num_bytes == 0) {
                // The client has disconnected
                printf("Client %s has disconnected\n", clients[num_clients].name);
                break;
            }

            // Process the message
            if (strncmp(msg, "/name ", 6) == 0) {
                // The client is changing their name
                strcpy(clients[num_clients].name, msg + 6);
                char name_msg[MAX_MSG_SIZE];
                sprintf(name_msg, "Your name is now %s\n", clients[num_clients].name);
                if (write(newsockfd, name_msg, strlen(name_msg)) == -1) {
                    perror("Could not send name message");
                    break;
                }
            } else {
                // The client is sending a message to all other clients
                for (int i = 0; i < num_clients; i++) {
                    if (clients[i].sockfd != newsockfd) {
                        char msg_to_send[MAX_MSG_SIZE];
                        sprintf(msg_to_send, "%s: %s", clients[num_clients].name, msg);
                        if (write(clients[i].sockfd, msg_to_send, strlen(msg_to_send)) == -1) {
                            perror("Could not send message to client");
                            break;
                        }
                    }
                }
            }
        }

        // Close the client's socket
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}