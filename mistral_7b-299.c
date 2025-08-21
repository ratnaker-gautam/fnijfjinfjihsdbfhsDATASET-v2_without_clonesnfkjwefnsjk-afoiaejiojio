//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define SERVER_IP "127.0.0.1"

int main(int argc, char const *argv[])
{
    int sockfd, connfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    socklen_t clilen;

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully!\n");

    // Preparing the sockaddr_in structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Binding the socket to the given port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    printf("Binding the socket to the port %d succeeded!\n", PORT);

    // Starting the server and listening for connections
    listen(sockfd, 5);
    printf("Server listening for connections on port %d...\n", PORT);

    // Accepting the incoming connection
    clilen = sizeof(cli_addr);
    if ((connfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    // Reading the message from the client
    memset(buffer, '\0', BUFFER_SIZE);
    read(connfd, buffer, BUFFER_SIZE);
    printf("Message received from client: %s\n", buffer);

    // Sending a message to the client
    memset(buffer, 'H', BUFFER_SIZE);
    buffer[strlen("Happy Dayz!")] = '\0';
    write(connfd, buffer, strlen(buffer) + 1);
    printf("Message sent to client: %s\n", buffer);

    // Closing the connection
    close(connfd);
    close(sockfd);

    // Exiting the program
    printf("Connection closed and program terminated successfully!\n");
    return 0;
}