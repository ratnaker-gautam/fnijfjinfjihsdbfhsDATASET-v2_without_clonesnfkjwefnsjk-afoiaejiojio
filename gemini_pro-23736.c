//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT1 8080
#define PORT2 8081
#define BUFSIZE 1024

int main() {
    int sockfd1, sockfd2, newsockfd1, newsockfd2;
    struct sockaddr_in serv_addr1, serv_addr2, cli_addr1, cli_addr2;
    socklen_t clilen1, clilen2;

    // Create a TCP socket for listening on port1
    sockfd1 = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd1 == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the specified port1
    serv_addr1.sin_family = AF_INET;
    serv_addr1.sin_addr.s_addr = INADDR_ANY;
    serv_addr1.sin_port = htons(PORT1);
    if (bind(sockfd1, (struct sockaddr *) &serv_addr1, sizeof(serv_addr1)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections on port1
    if (listen(sockfd1, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Create a TCP socket for listening on port2
    sockfd2 = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd2 == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the specified port2
    serv_addr2.sin_family = AF_INET;
    serv_addr2.sin_addr.s_addr = INADDR_ANY;
    serv_addr2.sin_port = htons(PORT2);
    if (bind(sockfd2, (struct sockaddr *) &serv_addr2, sizeof(serv_addr2)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections on port2
    if (listen(sockfd2, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept incoming connections on port1
        clilen1 = sizeof(cli_addr1);
        newsockfd1 = accept(sockfd1, (struct sockaddr *) &cli_addr1, &clilen1);
        if (newsockfd1 == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Accept incoming connections on port2
        clilen2 = sizeof(cli_addr2);
        newsockfd2 = accept(sockfd2, (struct sockaddr *) &cli_addr2, &clilen2);
        if (newsockfd2 == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Fork a child process to handle the connection
        if (fork() == 0) {
            // Close the listening sockets in the child process
            close(sockfd1);
            close(sockfd2);

            // Proxy data between the two sockets
            while (1) {
                char buf[BUFSIZE];
                int n;

                // Read data from the socket1 into the buffer
                n = read(newsockfd1, buf, sizeof(buf));
                if (n < 0) {
                    perror("read");
                    exit(EXIT_FAILURE);
                }

                // Write data from the buffer to the socket2
                n = write(newsockfd2, buf, n);
                if (n < 0) {
                    perror("write");
                    exit(EXIT_FAILURE);
                }

                // Read data from the socket2 into the buffer
                n = read(newsockfd2, buf, sizeof(buf));
                if (n < 0) {
                    perror("read");
                    exit(EXIT_FAILURE);
                }

                // Write data from the buffer to the socket1
                n = write(newsockfd1, buf, n);
                if (n < 0) {
                    perror("write");
                    exit(EXIT_FAILURE);
                }
            }

            // Close the sockets in the child process
            close(newsockfd1);
            close(newsockfd2);

            // Exit the child process
            exit(EXIT_SUCCESS);
        }

        // Close the sockets in the parent process
        close(newsockfd1);
        close(newsockfd2);
    }

    // Close the listening sockets in the parent process
    close(sockfd1);
    close(sockfd2);

    return 0;
}