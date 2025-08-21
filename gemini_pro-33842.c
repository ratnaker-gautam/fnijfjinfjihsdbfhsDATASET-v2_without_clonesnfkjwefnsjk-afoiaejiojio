//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number the server will listen on.
#define PORT 8080

// Define the maximum number of connections the server will handle at once.
#define MAX_CONNECTIONS 5

// Create a new socket.
int create_socket() {
    int sockfd;
    if((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Bind the socket to the port number.
int bind_socket(int sockfd) {
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    if(bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Listen for incoming connections.
int listen_for_connections(int sockfd) {
    if(listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Accept an incoming connection.
int accept_connection(int sockfd) {
    int newsockfd;
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);
    if((newsockfd = accept(sockfd, (struct sockaddr *)&addr, &addrlen)) == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    return newsockfd;
}

// Handle an incoming connection.
void handle_connection(int newsockfd) {
    // Read the request from the client.
    char request[1024];
    if(read(newsockfd, request, sizeof(request)) == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Parse the request.
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Check if the request is valid.
    if(strcmp(method, "GET") != 0 || strcmp(protocol, "HTTP/1.1") != 0) {
        // Send a 400 Bad Request response.
        char response[] = "HTTP/1.1 400 Bad Request\r\n\r\n";
        if(write(newsockfd, response, sizeof(response)) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
        return;
    }

    // Get the file from the path.
    FILE *file = fopen(path, "rb");
    if(file == NULL) {
        // Send a 404 Not Found response.
        char response[] = "HTTP/1.1 404 Not Found\r\n\r\n";
        if(write(newsockfd, response, sizeof(response)) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
        return;
    }

    // Send the file to the client.
    char buffer[1024];
    while(fread(buffer, sizeof(buffer), 1, file) > 0) {
        if(write(newsockfd, buffer, sizeof(buffer)) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    // Close the file.
    fclose(file);

    // Close the connection.
    close(newsockfd);
}

// Main function.
int main() {
    // Create a new socket.
    int sockfd = create_socket();

    // Bind the socket to the port number.
    bind_socket(sockfd);

    // Listen for incoming connections.
    listen_for_connections(sockfd);

    // Loop forever, accepting and handling incoming connections.
    while(1) {
        // Accept an incoming connection.
        int newsockfd = accept_connection(sockfd);

        // Handle the connection in a separate thread.
        pthread_t tid;
        pthread_create(&tid, NULL, (void *)handle_connection, (void *)newsockfd);
    }

    // Close the socket.
    close(sockfd);

    return 0;
}