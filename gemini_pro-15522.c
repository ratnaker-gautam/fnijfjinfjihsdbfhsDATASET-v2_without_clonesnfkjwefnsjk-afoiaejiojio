//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Client-side code
void client()
{
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send a message to the server
    char message[] = "Hello from client!";
    if (send(sockfd, message, strlen(message), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive a message from the server
    char buffer[1024];
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the message from the server
    printf("Received from server: %s\n", buffer);

    // Close the socket
    close(sockfd);
}

// Server-side code
void server()
{
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    clilen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (newsockfd == -1) {
        perror("accept");
        exit(1);
    }

    // Receive a message from the client
    char buffer[1024];
    if (recv(newsockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the message from the client
    printf("Received from client: %s\n", buffer);

    // Send a message to the client
    char message[] = "Hello from server!";
    if (send(newsockfd, message, strlen(message), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);
}

int main()
{
    // Create a thread for the client
    pthread_t client_thread;
    pthread_create(&client_thread, NULL, (void *)client, NULL);

    // Create a thread for the server
    pthread_t server_thread;
    pthread_create(&server_thread, NULL, (void *)server, NULL);

    // Join the threads
    pthread_join(client_thread, NULL);
    pthread_join(server_thread, NULL);

    return 0;
}