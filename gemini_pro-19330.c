//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// Scalable server function
void *server_routine(void *arg) {
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;

    // Creating socket file descriptor
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    // Filling server information
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Binding socket to the port
    if (bind(sockfd, (const struct sockaddr *)&servaddr,
             sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen to incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        len = sizeof(cliaddr);

        // Accept incoming connection
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr,
                            &len);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Handle client request
        char buffer[MAXLINE];
        int n;
        while ((n = read(newsockfd, buffer, MAXLINE)) > 0) {
            // Echo the received message back to the client
            write(newsockfd, buffer, n);
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return NULL;
}

int main() {
    // Create a thread to handle incoming connections
    pthread_t server_thread;
    pthread_create(&server_thread, NULL, server_routine, NULL);

    // Keep the main thread alive
    while (1) {
        sleep(1);
    }

    return 0;
}