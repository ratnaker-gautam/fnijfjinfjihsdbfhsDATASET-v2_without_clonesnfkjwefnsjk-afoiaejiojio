//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

// Client-side function
void client(int port) {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send data to the server
    char buffer[1024];
    printf("Enter a message: ");
    fgets(buffer, sizeof(buffer), stdin);
    write(sockfd, buffer, strlen(buffer));

    // Receive data from the server
    memset(buffer, 0, sizeof(buffer));
    read(sockfd, buffer, sizeof(buffer));
    printf("Received: %s", buffer);

    // Close the socket
    close(sockfd);
}

// Server-side function
void server(int port) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;

    // Create a socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the socket to the server address
    if (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listenfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    len = sizeof(cliaddr);
    connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len);
    if (connfd == -1) {
        perror("accept");
        exit(1);
    }

    // Receive data from the client
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    read(connfd, buffer, sizeof(buffer));

    // Send data back to the client
    char *response = "Hello, client!";
    write(connfd, response, strlen(response));

    // Close the connection
    close(connfd);
    close(listenfd);
}

int main() {
    int port = 8080;

    if (fork() == 0) {
        // Child process: server
        server(port);
    } else {
        // Parent process: client
        client(port);
    }

    return 0;
}