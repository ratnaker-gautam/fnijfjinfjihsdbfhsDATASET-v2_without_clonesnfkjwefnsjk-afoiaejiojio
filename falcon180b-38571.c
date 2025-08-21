//Falcon-180B DATASET v1.0 Category: Networking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

// Function to print error message and exit
void error(char *msg) {
    perror(msg);
    exit(0);
}

int main() {
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error creating socket");
    }

    // Set options on socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Set up server address structure
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Error binding socket");
    }

    // Listen on socket
    if (listen(sockfd, BACKLOG) < 0) {
        error("Error listening on socket");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept new connection
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);
        if (newsockfd < 0) {
            error("Error accepting connection");
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Send welcome message to client
        sprintf(buffer, "Welcome to the server, %s:%d!\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        send(newsockfd, buffer, strlen(buffer), 0);

        // Close connection
        close(newsockfd);
    }

    return 0;
}