//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAXLINE 1024

// Function to handle communication with the client
void handle_client(int sockfd)
{
    char buffer[MAXLINE];

    // Read the message from the client
    int n = read(sockfd, buffer, MAXLINE);
    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    // Process the message and generate a response
    char response[MAXLINE];
    snprintf(response, MAXLINE, "Received: %s", buffer);

    // Send the response to the client
    n = write(sockfd, response, strlen(response));
    if (n < 0) {
        perror("Error writing to socket");
        exit(1);
    }

    // Close the connection with the client
    close(sockfd);
}

int main()
{
    int server_sockfd, client_sockfd;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;

    // Create a server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set server address and port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Start listening for client connections
    if (listen(server_sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept a client connection
        client_len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Create a child process to handle the client
        pid_t child_pid = fork();
        if (child_pid < 0) {
            perror("Error creating child process");
            close(client_sockfd);
            continue;
        }
        else if (child_pid == 0) {
            // Child process
            handle_client(client_sockfd);
            exit(0);
        }
        else {
            // Parent process
            close(client_sockfd);
        }
    }

    // Close the server socket
    close(server_sockfd);

    return 0;
}