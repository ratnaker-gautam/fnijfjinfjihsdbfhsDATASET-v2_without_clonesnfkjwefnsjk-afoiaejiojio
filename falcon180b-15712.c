//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUF_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket.\n");
        exit(EXIT_FAILURE);
    }

    // Set server address
    portno = SERVER_PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(portno);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server.\n");
        exit(EXIT_FAILURE);
    }

    // Send message to server
    printf("Enter message: ");
    fgets(buffer, BUF_SIZE, stdin);
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive message from server
    memset(buffer, 0, BUF_SIZE);
    recv(sockfd, buffer, BUF_SIZE, 0);
    printf("Server response: %s\n", buffer);

    // Close socket
    close(sockfd);
    return 0;
}