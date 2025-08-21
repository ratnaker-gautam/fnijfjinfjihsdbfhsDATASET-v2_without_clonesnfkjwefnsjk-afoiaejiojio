//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/tcp.h>
#include <netinet/ip.h>

// Define the proxy server address
#define PROXY_IP "127.0.0.1"
#define PROXY_PORT 8080

// Function to handle incoming connections
void handle_connection(int sockfd) {
    char buffer[1024];
    int n;

    // Read the request
    printf("Reading request...\n");
    n = read(sockfd, buffer, sizeof(buffer));
    printf("Read %d bytes: %s\n", n, buffer);

    // Parse the request
    char* method = strtok(buffer, " ");
    char* url = strtok(NULL, " ");
    char* version = strtok(NULL, " ");

    // Send the response
    printf("Sending response...\n");
    if (strcmp(method, "GET") && strcmp(method, "HEAD")) {
        sprintf(buffer, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>404 Not Found</h1></body></html>\r\n");
        send(sockfd, buffer, strlen(buffer), 0);
    } else {
        sprintf(buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Proxy Server</h1></body></html>\r\n");
        send(sockfd, buffer, strlen(buffer), 0);
    }

    // Close the connection
    printf("Closing connection...\n");
    close(sockfd);
}

// Function to handle incoming connections
void handle_client_connection(int sockfd) {
    char buffer[1024];
    int n;

    // Read the request
    printf("Reading request...\n");
    n = read(sockfd, buffer, sizeof(buffer));
    printf("Read %d bytes: %s\n", n, buffer);

    // Parse the request
    char* method = strtok(buffer, " ");
    char* url = strtok(NULL, " ");
    char* version = strtok(NULL, " ");

    // Forward the request to the server
    printf("Forwarding request...\n");
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr(PROXY_IP);

    if (connect(server_fd, (struct sockaddr*)&server, sizeof(server)) == -1) {
        perror("connect");
        exit(1);
    }

    sprintf(buffer, "%s %s %s\r\n\r\n", method, url, version);
    write(server_fd, buffer, strlen(buffer));

    // Receive the response
    printf("Receiving response...\n");
    n = read(server_fd, buffer, sizeof(buffer));
    printf("Read %d bytes: %s\n", n, buffer);

    // Send the response back to the client
    printf("Sending response...\n");
    sprintf(buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Proxy Server</h1></body></html>\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Close the connections
    printf("Closing connections...\n");
    close(server_fd);
    close(sockfd);
}

int main() {
    // Create the socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address and port
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr(PROXY_IP);

    // Bind the socket to the server address and port
    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        int client_fd;
        struct sockaddr_in client;
        socklen_t client_len = sizeof(client);

        client_fd = accept(sockfd, (struct sockaddr*)&client, &client_len);
        if (client_fd == -1) {
            perror("accept");
            exit(1);
        }

        // Handle client connections
        if (client_fd == sockfd) {
            handle_client_connection(client_fd);
        } else {
            handle_connection(client_fd);
        }
    }

    return 0;
}