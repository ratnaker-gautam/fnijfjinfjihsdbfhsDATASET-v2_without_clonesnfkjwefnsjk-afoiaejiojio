//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_LINE 1024
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, new_sockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    char message[MAX_LINE];

    // Initialize variables
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) die("ERROR opening socket");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        die("ERROR on binding");

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        clilen = sizeof(cli_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (new_sockfd < 0) die("ERROR on accept");

        printf("Accepted connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr),
               ntohs(cli_addr.sin_port));

        // Read the message from the client
        memset(buffer, 0, BUFFER_SIZE);
        read(new_sockfd, buffer, BUFFER_SIZE);

        // Echo back the message to the client
        strcpy(message, "You said: ");
        strcat(message, buffer);
        write(new_sockfd, message, strlen(message));

        printf("Message from client: %s\n", buffer);

        // Close the connection
        close(new_sockfd);
    }

    // Close the listening socket
    close(sockfd);

    return 0;
}