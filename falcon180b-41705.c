//Falcon-180B DATASET v1.0 Category: Networking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, bytes_read;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    pid_t pid;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        // Accept incoming connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Fork a new process to handle the connection
        pid = fork();
        if (pid < 0) {
            printf("Error forking process\n");
            exit(1);
        } else if (pid == 0) {
            // Child process - handle connection
            close(sockfd);
            while (1) {
                bytes_read = recv(newsockfd, buffer, BUFFER_SIZE, 0);
                if (bytes_read <= 0) {
                    break;
                }
                send(newsockfd, buffer, bytes_read, 0);
            }
            close(newsockfd);
            exit(0);
        } else {
            // Parent process - continue listening for connections
            close(newsockfd);
        }
    }

    return 0;
}