//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Set the socket options
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error on accept");
            exit(1);
        }

        // Read the request from the client
        bzero(buffer, 256);
        read(newsockfd, buffer, 255);

        // Parse the request
        char *method = strtok(buffer, " ");
        char *path = strtok(NULL, " ");
        char *protocol = strtok(NULL, "\r\n");

        // Check the method
        if (strcmp(method, "GET") != 0) {
            // Send a 405 Method Not Allowed response
            send(newsockfd, "HTTP/1.1 405 Method Not Allowed\r\nContent-Length: 0\r\n\r\n", 48, 0);
            close(newsockfd);
            continue;
        }

        // Check the path
        if (strcmp(path, "/") == 0) {
            path = "/index.html";
        }

        // Read the file from the disk
        FILE *fp = fopen(path, "r");
        if (fp == NULL) {
            // Send a 404 Not Found response
            send(newsockfd, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n", 47, 0);
            close(newsockfd);
            continue;
        }

        // Get the file size
        fseek(fp, 0, SEEK_END);
        int file_size = ftell(fp);
        rewind(fp);

        // Send the response
        char response[512];
        sprintf(response, "HTTP/1.1 200 OK\r\nContent-Length: %d\r\n\r\n", file_size);
        send(newsockfd, response, strlen(response), 0);

        // Send the file
        char file_buffer[1024];
        while (fread(file_buffer, 1, 1024, fp) > 0) {
            send(newsockfd, file_buffer, 1024, 0);
        }

        // Close the file
        fclose(fp);

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}