//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080

int main(int argc, char *argv[])
{
    int sockfd, clientfd;
    struct sockaddr_in servaddr, clientaddr;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the specified port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
    {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("HTTP Proxy Server listening on port %d\n", PORT);

    // Accept incoming connections
    while (1)
    {
        socklen_t len = sizeof(clientaddr);
        clientfd = accept(sockfd, (struct sockaddr *)&clientaddr, &len);
        if (clientfd == -1)
        {
            perror("accept");
            continue;
        }

        // Create a child process to handle the client request
        pid_t pid = fork();
        if (pid == -1)
        {
            perror("fork");
            close(clientfd);
            continue;
        }

        // Child process handles the client request
        if (pid == 0)
        {
            char request[1024];
            char response[1024];
            int bytes_read;

            // Read the HTTP request from the client
            bytes_read = read(clientfd, request, sizeof(request));
            if (bytes_read == -1)
            {
                perror("read");
                exit(EXIT_FAILURE);
            }

            // Parse the HTTP request
            char *method = strtok(request, " ");
            char *path = strtok(NULL, " ");
            char *version = strtok(NULL, "\r\n");

            // Check if the request is valid
            if (strcmp(method, "GET") != 0)
            {
                sprintf(response, "HTTP/1.1 405 Method Not Allowed\r\n\r\n");
                write(clientfd, response, strlen(response));
                close(clientfd);
                exit(EXIT_SUCCESS);
            }

            // Send the HTTP request to the target server
            int targetfd = socket(AF_INET, SOCK_STREAM, 0);
            if (targetfd == -1)
            {
                perror("socket");
                exit(EXIT_FAILURE);
            }

            struct sockaddr_in target_addr;
            memset(&target_addr, 0, sizeof(target_addr));
            target_addr.sin_family = AF_INET;
            target_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
            target_addr.sin_port = htons(80);

            if (connect(targetfd, (struct sockaddr *)&target_addr, sizeof(target_addr)) == -1)
            {
                perror("connect");
                exit(EXIT_FAILURE);
            }

            write(targetfd, request, strlen(request));

            // Read the HTTP response from the target server
            bytes_read = read(targetfd, response, sizeof(response));
            if (bytes_read == -1)
            {
                perror("read");
                exit(EXIT_FAILURE);
            }

            // Send the HTTP response to the client
            write(clientfd, response, strlen(response));

            close(targetfd);
            close(clientfd);
            exit(EXIT_SUCCESS);
        }

        // Parent process continues listening for incoming connections
        close(clientfd);
    }

    close(sockfd);
    return 0;
}