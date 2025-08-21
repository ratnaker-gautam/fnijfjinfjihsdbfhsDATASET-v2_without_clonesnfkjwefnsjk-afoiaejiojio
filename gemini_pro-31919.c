//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#define PORT 8080

void server_setup(int *sockfd, int *newsockfd, struct sockaddr_in *serv_addr) {
    // Create a socket
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(serv_addr, 0, sizeof(*serv_addr));
    serv_addr->sin_family = AF_INET;
    serv_addr->sin_addr.s_addr = INADDR_ANY;
    serv_addr->sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(*sockfd, (struct sockaddr *) serv_addr, sizeof(*serv_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(*sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    *newsockfd = accept(*sockfd, (struct sockaddr *) NULL, NULL);
    if (*newsockfd == -1) {
        perror("accept");
        exit(1);
    }
}

void client_setup(int *sockfd, struct sockaddr_in *serv_addr) {
    // Create a socket
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(serv_addr, 0, sizeof(*serv_addr));
    serv_addr->sin_family = AF_INET;
    serv_addr->sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr->sin_port = htons(PORT);

    // Connect to the server
    if (connect(*sockfd, (struct sockaddr *) serv_addr, sizeof(*serv_addr)) == -1) {
        perror("connect");
        exit(1);
    }
}

void send_and_receive(int sockfd) {
    char buffer[1024];
    while (1) {
        // Send a message to the server
        printf("Enter a message to send to the server: ");
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "exit\n") == 0) {
            break;
        }
        if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
            perror("send");
            exit(1);
        }

        // Receive a message from the server
        if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
            perror("recv");
            exit(1);
        }
        printf("Received from server: %s", buffer);
    }
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr;

    // Server setup
    server_setup(&sockfd, &newsockfd, &serv_addr);

    // Client setup
    client_setup(&sockfd, &serv_addr);

    // Send and receive data
    send_and_receive(sockfd);

    // Close the sockets
    close(sockfd);
    close(newsockfd);

    return 0;
}