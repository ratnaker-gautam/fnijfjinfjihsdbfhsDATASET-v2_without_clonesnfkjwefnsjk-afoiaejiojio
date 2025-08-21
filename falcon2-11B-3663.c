//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>

#define SERVER_IP "192.168.0.2"
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int clilen;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up server address struct
    memset((char *) &serv_addr, '\0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(SERVER_PORT);

    // Bind to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("ERROR on listening");
        exit(1);
    }

    while (1) {
        // Accept a connection
        clilen = sizeof(cli_addr);
        if ((newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Read data from the client
        bzero(buffer, BUFFER_SIZE);
        read(newsockfd, buffer, BUFFER_SIZE);

        // Parse the command and send back the response
        char *command = strtok(buffer, " ");
        if (strcmp(command, "on") == 0) {
            // Turn on the light
            // Your code here to turn on the light
        } else if (strcmp(command, "off") == 0) {
            // Turn off the light
            // Your code here to turn off the light
        } else {
            // Invalid command
            printf("Invalid command\n");
        }

        // Close the socket
        close(newsockfd);
    }

    return 0;
}