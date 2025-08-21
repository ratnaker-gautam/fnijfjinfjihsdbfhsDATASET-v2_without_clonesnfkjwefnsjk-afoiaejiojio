//GEMINI-pro DATASET v1.0 Category: Networking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

// Defines for error handling
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

// Define the network settings
#define PORT 54321
#define HOST "localhost"

int main(int argc, char **argv) {
    // Define the socket variables
    int sockfd, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // Accept the incoming connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        // Spawn a child process to handle the connection
        pid_t childpid = fork();
        if (childpid == 0) {  // Child process
            // Close the original socket
            close(sockfd);

            // Read the data from the client
            char buffer[256];
            n = read(newsockfd, buffer, sizeof(buffer));
            if (n < 0) {
                perror("Error reading from socket");
                exit(EXIT_FAILURE);
            }
            size_t len = strlen(buffer);
            buffer[len-1] = '\0';  // Strip the newline

            // Print the data to the console
            while (1) {
                printf("[Client %s] Received: %s\n", inet_ntoa(cli_addr.sin_addr), buffer);
                
                // Send a response to the client
                char *response = "Hello from the server\n";
                n = write(newsockfd, response, strlen(response));
                if (n < 0) {
                    perror("Error writing to socket");
                    exit(EXIT_FAILURE);
                }
            }

            // Close the new socket
            close(newsockfd);
            exit(EXIT_SUCCESS);
        } else {  // Parent process
            // Close the new socket
            close(newsockfd);
        }
    }

    return EXIT_SUCCESS;
}