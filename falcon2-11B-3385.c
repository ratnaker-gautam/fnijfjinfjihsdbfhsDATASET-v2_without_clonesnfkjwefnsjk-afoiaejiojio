//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to create a TCP socket
int create_socket(int port) {
    int sockfd;
    struct sockaddr_in server_address;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Error setting socket option");
        return -1;
    }

    if (bind(sockfd, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        return -1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        return -1;
    }

    return sockfd;
}

// Function to accept a connection
int accept_connection(int sockfd) {
    struct sockaddr_in client_address;
    int client_sockfd;

    socklen_t client_len = sizeof(client_address);

    client_sockfd = accept(sockfd, (struct sockaddr *) &client_address, &client_len);
    if (client_sockfd < 0) {
        perror("Error accepting connection");
        return -1;
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

    return client_sockfd;
}

// Function to handle incoming data
int handle_data(int sockfd, char *buffer, int buffer_size) {
    int bytes_read;
    char *token;

    token = strtok(buffer, " ");
    while (token!= NULL) {
        // Process the token here
        printf("Token: %s\n", token);

        token = strtok(NULL, " ");
    }

    return 0;
}

// Main function
int main() {
    int server_port = 8080;
    int sockfd;
    int client_sockfd;
    char buffer[1024];

    // Create a socket
    sockfd = create_socket(server_port);
    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Accept incoming connections
    client_sockfd = accept_connection(sockfd);
    if (client_sockfd < 0) {
        perror("Error accepting connection");
        return -1;
    }

    // Receive data from client
    bzero(buffer, sizeof(buffer));
    if (read(client_sockfd, buffer, sizeof(buffer)) < 0) {
        perror("Error reading data");
        return -1;
    }

    // Handle the data
    handle_data(sockfd, buffer, sizeof(buffer));

    close(client_sockfd);
    close(sockfd);

    return 0;
}