//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Client function
void client() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[1024];

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Filling server information
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connecting to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Sending message to server
    strcpy(buffer, "Hello from client");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receiving message from server
    read(sockfd, buffer, 1024);
    printf("From server: %s\n", buffer);

    // Closing the socket
    close(sockfd);
}

// Server function
void server() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &valread, sizeof(valread))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Filling server information
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Binding the socket with the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accepting connection from client
    int addrlen = sizeof(cliaddr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &addrlen)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receiving message from client
    valread = read(newsockfd, buffer, 1024);
    printf("From client: %s\n", buffer);

    // Sending message to client
    strcpy(buffer, "Hello from server");
    send(newsockfd, buffer, strlen(buffer), 0);

    // Closing the sockets
    close(newsockfd);
    close(sockfd);
}

int main() {
    // Creating threads for client and server
    pthread_t client_thread, server_thread;

    // Creating client thread
    pthread_create(&client_thread, NULL, (void *)client, NULL);

    // Creating server thread
    pthread_create(&server_thread, NULL, (void *)server, NULL);

    // Joining the threads
    pthread_join(client_thread, NULL);
    pthread_join(server_thread, NULL);

    return 0;
}