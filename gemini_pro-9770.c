//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10

int main() {
    int sockfd, newsockfd, opt = 1;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Initialize server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, BACKLOG) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    while (1) {
        // Accept incoming connections
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd == -1) {
            perror("accept");
            return EXIT_FAILURE;
        }

        // Get the client's IP address
        char *client_ip = inet_ntoa(cli_addr.sin_addr);

        // Print the client's IP address
        printf("Client IP: %s\n", client_ip);

        // Fork a new process to handle the client connection
        int pid = fork();
        if (pid == -1) {
            perror("fork");
            return EXIT_FAILURE;
        }

        // Child process
        if (pid == 0) {
            // Close the server socket
            close(sockfd);

            // Read data from the client
            int n = read(newsockfd, buffer, sizeof(buffer));
            if (n == -1) {
                perror("read");
                return EXIT_FAILURE;
            }

            // Print the data received from the client
            printf("Data received from client: %s\n", buffer);

            // Write data to the client
            n = write(newsockfd, buffer, n);
            if (n == -1) {
                perror("write");
                return EXIT_FAILURE;
            }

            // Close the client socket
            close(newsockfd);

            // Exit the child process
            exit(EXIT_SUCCESS);
        }

        // Parent process
        else {
            // Close the client socket
            close(newsockfd);
        }
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}