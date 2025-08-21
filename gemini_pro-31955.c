//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];
    int addrlen = sizeof(cliaddr);

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Setting server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Binding socket to server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accepting client connections in an infinite loop
    while (1) {
        // Accept the incoming connection
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, (socklen_t *)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Fork a child process to handle the client request
        pid_t child_pid = fork();
        if (child_pid == 0) {
            // Child process
            close(sockfd);  // Close the listening socket in the child process

            // Receive and echo messages from the client
            while (1) {
                // Read message from client
                valread = read(newsockfd, buffer, sizeof(buffer));
                if (valread <= 0) {
                    // Client disconnected
                    printf("Client disconnected\n");
                    break;
                }

                // Echo message back to client
                send(newsockfd, buffer, valread, 0);
            }

            close(newsockfd);  // Close the client socket
            exit(0);
        } else if (child_pid < 0) {
            // Fork failed, handle error
            perror("fork failed");
            exit(EXIT_FAILURE);
        }

        // Parent process
        close(newsockfd);  // Close the client socket in the parent process
    }

    // Close the listening socket in the parent process
    close(sockfd);

    return 0;
}