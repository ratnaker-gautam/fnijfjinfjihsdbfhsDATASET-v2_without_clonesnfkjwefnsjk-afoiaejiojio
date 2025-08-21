//Gemma-7B DATASET v1.0 Category: Email Client ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <pwd.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, port, client_len;
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;
    struct passwd *pwd;
    char *home_dir;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    client_len = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (newsockfd < 0) {
        perror("Error accepting client");
        exit(1);
    }

    // Send a welcome message to the client
    strcpy(buffer, "Welcome to the mail server!");
    write(newsockfd, buffer, strlen(buffer));

    // Receive a message from the client
    read(newsockfd, buffer, MAX_BUFFER_SIZE);
    printf("Client: %s\n", buffer);

    // Send a response to the client
    strcpy(buffer, "Message received.");
    write(newsockfd, buffer, strlen(buffer));

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}