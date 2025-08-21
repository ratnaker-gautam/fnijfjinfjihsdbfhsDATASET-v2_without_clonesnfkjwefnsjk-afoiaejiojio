//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define REMOTE_HOST "192.168.1.1"

int main() {
    int sockfd, connfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE] = {0};

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the specified address and port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 1);

    // Accept an incoming connection
    if ((connfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len)) < 0) {
        perror("accept error");
        exit(EXIT_FAILURE);
    }

    printf("Connected to remote host: %s:%d\n",
           inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    // Send data to the remote host
    if (send(connfd, "Hello, world!", strlen("Hello, world!"), 0) < 0) {
        perror("send error");
        exit(EXIT_FAILURE);
    }

    // Receive data from the remote host
    len = recv(connfd, buffer, BUFFER_SIZE, 0);
    if (len <= 0) {
        perror("recv error");
        exit(EXIT_FAILURE);
    }

    printf("Received %d bytes from remote host:\n", len);
    printf("%s\n", buffer);

    // Close the connection
    close(connfd);
    close(sockfd);

    return EXIT_SUCCESS;
}