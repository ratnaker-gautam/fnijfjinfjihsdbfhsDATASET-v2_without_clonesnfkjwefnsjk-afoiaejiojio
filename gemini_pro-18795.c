//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int listenfd, connfd, n;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr, cliaddr;

    // Create a TCP socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    // Initialize the server address
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    // Listen for incoming connections
    listen(listenfd, 10);

    // Loop forever, accepting and processing connections
    for (;;) {
        // Accept an incoming connection
        socklen_t len = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len);

        // Read the request from the client
        n = read(connfd, buffer, MAXLINE);
        buffer[n] = '\0';

        // Parse the request
        char *method = strtok(buffer, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Print the request
        printf("Request:\n%s\n", buffer);
        // Find the host header
        char *host = strstr(buffer, "Host: ");
        if (host != NULL) {
            host += strlen("Host: ");
            char *endhost = strchr(host, '\r');
            if (endhost != NULL) {
                *endhost = '\0';
                // printf("Host: %s\n", host);
            }
        }

        // Connect to the remote server
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in remoteaddr;
        bzero(&remoteaddr, sizeof(remoteaddr));
        remoteaddr.sin_family = AF_INET;
        if (inet_pton(AF_INET, host, &remoteaddr.sin_addr) <= 0) {
            perror("inet_pton");
            exit(1);
        }
        remoteaddr.sin_port = htons(80);
        if (connect(sockfd, (struct sockaddr *) &remoteaddr, sizeof(remoteaddr)) < 0) {
            perror("connect");
            exit(1);
        }

        // Send the request to the remote server
        write(sockfd, buffer, strlen(buffer));

        // Read the response from the remote server
        char response[MAXLINE];
        int response_size = 0;
        while ((n = read(sockfd, response + response_size, MAXLINE - response_size)) > 0) {
            response_size += n;
        }
        response[response_size] = '\0';
        // Print the response
        printf("Response:\n%s\n", response);

        // Send the response to the client
        write(connfd, response, strlen(response));

        // Close the connection
        close(connfd);
    }

    // Close the listening socket
    close(listenfd);

    return 0;
}