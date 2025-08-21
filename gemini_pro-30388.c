//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define MAX_REQUEST_SIZE 1024

struct client_info {
    int sockfd;
    struct sockaddr_in addr;
    char request[MAX_REQUEST_SIZE];
    char response[MAX_REQUEST_SIZE];
};

int main() {
    int server_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    int num_connections = 0;
    struct client_info clients[MAX_CONNECTIONS];

    // Create a TCP socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Add the client to the list of clients
        clients[num_connections].sockfd = client_sockfd;
        clients[num_connections].addr = client_addr;
        num_connections++;

        // Fork a child process to handle the client
        int pid = fork();
        if (pid == 0) {
            // Child process
            close(server_sockfd);

            // Receive the request from the client
            int num_bytes_received = recv(client_sockfd, clients[num_connections].request, MAX_REQUEST_SIZE, 0);
            if (num_bytes_received == -1) {
                perror("recv");
                exit(EXIT_FAILURE);
            }

            // Parse the request
            char *method = strtok(clients[num_connections].request, " ");
            char *path = strtok(NULL, " ");
            char *version = strtok(NULL, "\r\n");

            // Generate the response
            sprintf(clients[num_connections].response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");

            // Send the response to the client
            int num_bytes_sent = send(client_sockfd, clients[num_connections].response, strlen(clients[num_connections].response), 0);
            if (num_bytes_sent == -1) {
                perror("send");
                exit(EXIT_FAILURE);
            }

            // Close the client socket
            close(client_sockfd);

            exit(EXIT_SUCCESS);
        } else if (pid > 0) {
            // Parent process
            close(client_sockfd);
        } else {
            // Fork failed
            perror("fork");
            return EXIT_FAILURE;
        }
    }

    // Close the server socket
    close(server_sockfd);

    return EXIT_SUCCESS;
}