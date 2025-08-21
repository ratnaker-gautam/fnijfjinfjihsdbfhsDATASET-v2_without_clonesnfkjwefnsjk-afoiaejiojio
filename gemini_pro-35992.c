//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;

    // Creating a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Initializing the server address structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Binding the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accepting incoming connections
    len = sizeof(cliaddr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
        if (newsockfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Create a child process to handle the new connection
        if (fork() == 0) {
            close(sockfd);

            // Reading the request from the client
            char request[1024];
            read(newsockfd, request, sizeof(request));

            // Parsing the request
            char *method = strtok(request, " ");
            char *path = strtok(NULL, " ");
            char *version = strtok(NULL, "\r\n");

            // Checking if the request is valid
            if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
                // Sending a 400 Bad Request response
                char response[] = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
                write(newsockfd, response, strlen(response));
                close(newsockfd);
                exit(EXIT_FAILURE);
            }

            // Checking if the path is valid
            if (strcmp(path, "/") != 0) {
                // Sending a 404 Not Found response
                char response[] = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
                write(newsockfd, response, strlen(response));
                close(newsockfd);
                exit(EXIT_FAILURE);
            }

            // Sending a 200 OK response
            char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 11\r\n\r\nHello world!";
            write(newsockfd, response, strlen(response));

            // Closing the connection
            close(newsockfd);
            exit(EXIT_SUCCESS);
        }
    }

    // Closing the server socket
    close(sockfd);

    return 0;
}