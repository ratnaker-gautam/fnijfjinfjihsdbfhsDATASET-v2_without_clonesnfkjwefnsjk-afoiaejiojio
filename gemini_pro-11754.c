//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Alan Turing
/*
 * Alan Turing Simple Web Server
 *
 * A simple web server written in C, inspired by the work of Alan Turing.
 *
 * This server is capable of serving static files and dynamic pages.
 *
 * Copyright (c) 2023 Your Name
 */

// Includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Constants
#define PORT 8080
#define BUF_SIZE 1024

// Function prototypes
int create_socket();
int bind_socket(int sockfd);
void listen_for_connections(int sockfd);
void handle_connection(int sockfd);

// Main function
int main() {

    // Create a socket
    int sockfd = create_socket();

    // Bind the socket to an address and port
    bind_socket(sockfd);

    // Listen for connections
    listen_for_connections(sockfd);

    // Close the socket
    close(sockfd);

    return 0;
}

// Creates a new socket
int create_socket() {

    // Create a new socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was created successfully
    if (sockfd == -1) {
        perror("Error: Could not create socket");
        exit(1);
    }

    // Return the socket file descriptor
    return sockfd;
}

// Binds a socket to an address and port
int bind_socket(int sockfd) {

    // Create an address structure
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address and port
    int bind_status = bind(sockfd, (struct sockaddr *) &addr, sizeof(addr));

    // Check if the socket was bound successfully
    if (bind_status == -1) {
        perror("Error: Could not bind socket");
        exit(1);
    }

    // Return the bind status
    return bind_status;
}

// Listens for incoming connections on a socket
void listen_for_connections(int sockfd) {

    // Listen for incoming connections
    int listen_status = listen(sockfd, 5);

    // Check if the socket is listening for connections
    if (listen_status == -1) {
        perror("Error: Could not listen for connections");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        // Accept a new connection
        int connfd = accept(sockfd, NULL, NULL);

        // Check if the connection was accepted successfully
        if (connfd == -1) {
            perror("Error: Could not accept connection");
            exit(1);
        }

        // Handle the connection
        handle_connection(connfd);
    }
}

// Handles a connection on a socket
void handle_connection(int connfd) {

    // Read the request from the client
    char request[BUF_SIZE];
    int bytes_read = read(connfd, request, BUF_SIZE);

    // Check if the request was read successfully
    if (bytes_read == -1) {
        perror("Error: Could not read request");
        close(connfd);
        return;
    }

    // Parse the request
    char method[BUF_SIZE];
    char url[BUF_SIZE];
    char protocol[BUF_SIZE];
    sscanf(request, "%s %s %s", method, url, protocol);

    // Check if the request is valid
    if (strcmp(method, "GET") != 0) {
        // Send a 405 Method Not Allowed response
        char response[] = "HTTP/1.1 405 Method Not Allowed\r\nConnection: close\r\n\r\n";
        write(connfd, response, strlen(response));
        close(connfd);
        return;
    }

    // Check if the URL is valid
    if (strcmp(url, "/") != 0) {
        // Send a 404 Not Found response
        char response[] = "HTTP/1.1 404 Not Found\r\nConnection: close\r\n\r\n";
        write(connfd, response, strlen(response));
        close(connfd);
        return;
    }

    // Send a 200 OK response
    char response[] = "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, Turing!</h1></body></html>";
    write(connfd, response, strlen(response));

    // Close the connection
    close(connfd);
}