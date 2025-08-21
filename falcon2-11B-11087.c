//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

// Function to read a message from the client
int read_message(int sockfd, char* buffer, int size) {
    int n = 0;
    while (n < size && (n = read(sockfd, buffer + n, size - n)) > 0) {
    }
    if (n == -1) {
        perror("Error reading from socket");
        return -1;
    }
    buffer[n] = '\0'; // Null terminate the string
    return n;
}

// Function to write a message to the client
int write_message(int sockfd, char* message, int size) {
    int n = 0;
    while (n < size && (n = write(sockfd, message + n, size - n)) > 0) {
    }
    if (n == -1) {
        perror("Error writing to socket");
        return -1;
    }
    return n;
}

// Main function
int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in socket creation");
        exit(EXIT_FAILURE);
    }

    portno = 8080;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error in binding");
        exit(EXIT_FAILURE);
    }
    if (listen(sockfd, 5) < 0) {
        perror("Error in listening");
        exit(EXIT_FAILURE);
    }

    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = htons(0);
        int clilen = sizeof(cli_addr);
        sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (sockfd < 0) {
            perror("Error in accept");
            exit(EXIT_FAILURE);
        }
        printf("Connection established with client\n");

        char message[1024];
        int n = read_message(sockfd, message, sizeof(message));
        if (n == -1) {
            perror("Error reading message");
            exit(EXIT_FAILURE);
        }
        printf("Message from client: %s\n", message);

        write_message(sockfd, "Server received your message\n", strlen("Server received your message\n") + 1);
        close(sockfd);
        break;
    }

    return 0;
}