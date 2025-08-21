//GEMINI-pro DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char const *argv[]) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    int newsockfd;
    struct sockaddr_in cliaddr;
    socklen_t clilen;
    while (1) {
        clilen = sizeof(cliaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (newsockfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Fork the process to handle the new connection
        if (fork() == 0) {
            // Child process - handle the connection
            close(sockfd);

            // Read the request from the client
            char buffer[1024];
            memset(buffer, 0, sizeof(buffer));
            int n = read(newsockfd, buffer, sizeof(buffer));
            if (n == -1) {
                perror("read");
                exit(EXIT_FAILURE);
            }

            // Parse the request and generate a response
            char *method = strtok(buffer, " ");
            char *path = strtok(NULL, " ");
            char *protocol = strtok(NULL, " ");

            char response[1024];
            memset(response, 0, sizeof(response));
            if (strcmp(method, "GET") == 0 && strcmp(path, "/") == 0) {
                sprintf(response, "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello, world!</h1>");
            } else {
                sprintf(response, "HTTP/1.1 404 Not Found\nContent-Type: text/html\n\n<h1>404 Not Found</h1>");
            }

            // Write the response to the client
            n = write(newsockfd, response, strlen(response));
            if (n == -1) {
                perror("write");
                exit(EXIT_FAILURE);
            }

            // Close the connection
            close(newsockfd);

            exit(EXIT_SUCCESS);
        } else {
            // Parent process - continue listening for incoming connections
            close(newsockfd);
        }
    }

    return 0;
}