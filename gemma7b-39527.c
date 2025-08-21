//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>

#define PORT 8080
#define HOST "localhost"

int main() {
    int sockfd, newsockfd, clientlen, n;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;
    time_t start, end;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(HOST);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0) {
            perror("Error accepting client");
            continue;
        }

        // Send a welcome message to the client
        n = write(newsockfd, "Welcome to the uptime monitor!", 28);
        if (n < 0) {
            perror("Error sending message");
            close(newsockfd);
            continue;
        }

        // Start the timer
        start = time(NULL);

        // Receive data from the client
        n = read(newsockfd, buffer, 1024);
        if (n < 0) {
            perror("Error reading data");
            close(newsockfd);
            continue;
        }

        // Send a confirmation message to the client
        n = write(newsockfd, "Data received.", 13);
        if (n < 0) {
            perror("Error sending message");
            close(newsockfd);
            continue;
        }

        // End the timer
        end = time(NULL);

        // Calculate the uptime
        int uptime = (end - start) * 100;

        // Send the uptime to the client
        n = write(newsockfd, "Uptime: ", 8);
        if (n < 0) {
            perror("Error sending message");
            close(newsockfd);
            continue;
        }
        n = write(newsockfd, uptime, 3);
        if (n < 0) {
            perror("Error sending message");
            close(newsockfd);
            continue;
        }

        // Close the connection
        close(newsockfd);
    }

    return 0;
}