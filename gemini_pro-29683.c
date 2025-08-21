//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#define PORT 5566
#define BUFFER_SIZE 1024

// Function to handle incoming connections
void handle_connection(int sockfd) {
    char buffer[BUFFER_SIZE];
    int n;

    // Read data from the client
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    // Check if the data is a valid command
    if (strcmp(buffer, "ls") != 0 && strcmp(buffer, "pwd") != 0 && strcmp(buffer, "whoami") != 0) {
        // Send an error message to the client
        n = write(sockfd, "Invalid command", 15);
        if (n < 0) {
            perror("Error writing to socket");
            exit(1);
        }

        // Close the connection
        close(sockfd);
        return;
    }

    // Execute the command
    FILE *fp = popen(buffer, "r");
    if (fp == NULL) {
        perror("Error executing command");
        exit(1);
    }

    // Read the output of the command
    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        // Send the output to the client
        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("Error writing to socket");
            exit(1);
        }
    }

    // Close the connection
    close(sockfd);
}

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the port number
    portno = PORT;

    // Set the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // Fork a child process to handle the connection
        pid_t pid = fork();
        if (pid < 0) {
            perror("Error creating child process");
            exit(1);
        } else if (pid == 0) {
            // Child process
            close(sockfd);
            handle_connection(newsockfd);
            exit(0);
        } else {
            // Parent process
            close(newsockfd);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}