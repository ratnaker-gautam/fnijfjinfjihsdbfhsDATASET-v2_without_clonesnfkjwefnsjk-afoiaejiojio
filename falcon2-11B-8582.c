//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: satisfied
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>

int main(int argc, char *argv[]) {
    int sockfd, numbytes, clientlen, optval;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[1024];

    // Set up the server address struct
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(1234);

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("ERROR on binding");
        return 1;
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    printf("Waiting for a connection...\n");

    while (1) {
        clientlen = sizeof(clientaddr);
        sockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);
        if (sockfd < 0) {
            perror("ERROR on accept");
            continue;
        }

        printf("Connected by client with address: %s\n", inet_ntoa(clientaddr.sin_addr));

        // Send a message to the client
        numbytes = send(sockfd, "Welcome to the Internet Speed Test Server!\n", strlen("Welcome to the Internet Speed Test Server!")+1, 0);
        if (numbytes < 0) {
            perror("ERROR sending message");
            close(sockfd);
            continue;
        }

        // Receive a message from the client
        numbytes = recv(sockfd, buffer, 1024, 0);
        if (numbytes < 0) {
            perror("ERROR receiving message");
            close(sockfd);
            continue;
        }

        // Print the message
        printf("Received from client: %s\n", buffer);

        // Close the socket
        close(sockfd);
    }

    return 0;
}