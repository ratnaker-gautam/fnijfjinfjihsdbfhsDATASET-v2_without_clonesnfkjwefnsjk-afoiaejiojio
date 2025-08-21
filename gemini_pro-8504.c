//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

// Define the client and server ports
#define CLIENT_PORT 5000
#define SERVER_PORT 6000

// Create a socket for the client or server
int create_socket(int port) {
    int sockfd;
    struct sockaddr_in addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket address
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Start the client
void start_client() {
    int sockfd, len;
    struct sockaddr_in addr;
    char buffer[1024];

    // Create a socket
    sockfd = create_socket(CLIENT_PORT);

    // Connect to the server
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send data to the server
    strcpy(buffer, "Hello from client");
    len = strlen(buffer);

    if (send(sockfd, buffer, len, 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive data from the server
    memset(buffer, 0, sizeof(buffer));
    len = recv(sockfd, buffer, 1024, 0);

    if (len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the data received from the server
    printf("Received from server: %s\n", buffer);

    // Close the socket
    close(sockfd);
}

// Start the server
void start_server() {
    int sockfd, newsockfd, len;
    struct sockaddr_in addr, cliaddr;
    char buffer[1024];

    // Create a socket
    sockfd = create_socket(SERVER_PORT);

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    len = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);

    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client
    memset(buffer, 0, sizeof(buffer));
    len = recv(newsockfd, buffer, 1024, 0);

    if (len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the data received from the client
    printf("Received from client: %s\n", buffer);

    // Send data to the client
    strcpy(buffer, "Hello from server");
    len = strlen(buffer);

    if (send(newsockfd, buffer, len, 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);
}

// Main function
int main() {
    // Create threads for the client and server
    pthread_t client_thread, server_thread;

    // Start the client and server threads
    pthread_create(&client_thread, NULL, (void *)start_client, NULL);
    pthread_create(&server_thread, NULL, (void *)start_server, NULL);

    // Join the client and server threads
    pthread_join(client_thread, NULL);
    pthread_join(server_thread, NULL);

    return 0;
}