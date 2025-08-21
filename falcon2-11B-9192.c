//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 21
#define BUFSIZE 1024

int main() {
    struct sockaddr_in serverAddr;
    int sockfd, n;
    char buffer[BUFSIZE];
    char command[BUFSIZE];
    char response[BUFSIZE];
    struct hostent *server;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the address struct
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("Error connecting");
        exit(1);
    }

    printf("Connected to server.\n");

    // Send a command
    strcpy(command, "USER anonymous");
    if (send(sockfd, command, strlen(command), 0) == -1) {
        perror("Error sending command");
        exit(1);
    }
    printf("Sent: %s\n", command);

    strcpy(command, "PASS password");
    if (send(sockfd, command, strlen(command), 0) == -1) {
        perror("Error sending command");
        exit(1);
    }
    printf("Sent: %s\n", command);

    // Receive response
    if (recv(sockfd, response, BUFSIZE, 0) == -1) {
        perror("Error receiving response");
        exit(1);
    }
    printf("Received: %s\n", response);

    // Disconnect from the server
    close(sockfd);

    return 0;
}