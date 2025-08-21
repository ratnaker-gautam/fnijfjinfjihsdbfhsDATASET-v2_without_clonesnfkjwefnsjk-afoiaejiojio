//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Define the maximum number of clients and the maximum length of a message
#define MAX_CLIENTS 10
#define MAX_MSG_LEN 1024

// Define the port number to use
#define PORT 8080

// Create a socket
int create_socket()
{
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket descriptor
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT,
                &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Accept a new client connection
int accept_client(int sockfd)
{
    struct sockaddr_in cliaddr;
    int len = sizeof(cliaddr);

    // Accept a new connection
    int newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    return newsockfd;
}

// Send a message to a client
int send_message(int sockfd, char *msg)
{
    int n;

    // Send the message
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    return n;
}

// Receive a message from a client
int receive_message(int sockfd, char *msg)
{
    int n;

    // Receive the message
    n = read(sockfd, msg, MAX_MSG_LEN);
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    return n;
}

// Close a client connection
int close_client(int sockfd)
{
    // Close the connection
    close(sockfd);

    return 0;
}

// Main function
int main()
{
    int sockfd, newsockfd;
    char msg[MAX_MSG_LEN];

    // Create a socket
    sockfd = create_socket();

    // Accept new clients
    while (1) {
        // Accept a new client connection
        newsockfd = accept_client(sockfd);

        // Send a welcome message to the new client
        send_message(newsockfd, "Welcome to the chat server!\n");

        // Receive messages from the new client
        while (1) {
            // Receive a message from the new client
            receive_message(newsockfd, msg);

            // Print the message to the console
            printf("Client: %s\n", msg);

            // Send the message back to the new client
            send_message(newsockfd, msg);
        }

        // Close the client connection
        close_client(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}