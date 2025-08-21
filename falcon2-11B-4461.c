//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define MAX_BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    int server_sockfd, client_sockfd, portno, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];
    char *method, *uri, *version;
    char *host, *port;

    // Initialize socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Start listening on port
    listen(server_sockfd, 5);
    printf("Listening on port 8080...\n");

    // Accept incoming connections
    while (1) {
        // Accept connection from client
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&n);
        if (client_sockfd < 0) {
            perror("accept");
            continue;
        }

        // Read request from client
        bzero(buffer, MAX_BUFFER_SIZE);
        n = read(client_sockfd, buffer, MAX_BUFFER_SIZE);
        if (n < 0) {
            perror("read");
            close(client_sockfd);
            continue;
        }

        // Parse request
        method = strtok(buffer, " \t\n\r\f\v");
        uri = strtok(NULL, " \t\n\r\f\v");
        version = strtok(NULL, " \t\n\r\f\v");
        host = strtok(NULL, " \t\n\r\f\v");
        port = strtok(NULL, " \t\n\r\f\v");

        // Forward request to server
        if (strcmp(method, "CONNECT") == 0) {
            printf("CONNECT %s %s\n", host, port);
            send(server_sockfd, buffer, strlen(buffer), 0);
        } else {
            printf("GET %s %s HTTP/1.1\n", uri, port);
            send(server_sockfd, buffer, strlen(buffer), 0);
        }

        // Read response from server
        bzero(buffer, MAX_BUFFER_SIZE);
        n = read(server_sockfd, buffer, MAX_BUFFER_SIZE);
        if (n < 0) {
            perror("read");
            close(client_sockfd);
            continue;
        }

        // Write response to client
        write(client_sockfd, buffer, n);
        printf("Sent response to client.\n");

        // Close connections
        close(client_sockfd);
        close(server_sockfd);
    }

    return 0;
}