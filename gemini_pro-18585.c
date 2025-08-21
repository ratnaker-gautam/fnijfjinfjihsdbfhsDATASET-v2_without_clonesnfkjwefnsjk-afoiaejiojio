//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to a port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept a connection
    len = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (newsockfd < 0) {
        perror("accept");
        exit(1);
    }

    // Read the request
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
        perror("read");
        exit(1);
    }

    // Parse the request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(path, "/light") != 0 || strcmp(http_version, "HTTP/1.1") != 0) {
        // Send a 400 Bad Request response
        char response[] = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
        if (write(newsockfd, response, sizeof(response)) < 0) {
            perror("write");
            exit(1);
        }
        close(newsockfd);
        return 1;
    }

    // Turn on the light
    // ...

    // Send a 200 OK response
    char response[] = "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n";
    if (write(newsockfd, response, sizeof(response)) < 0) {
        perror("write");
        exit(1);
    }

    // Close the connection
    close(newsockfd);
    return 0;
}