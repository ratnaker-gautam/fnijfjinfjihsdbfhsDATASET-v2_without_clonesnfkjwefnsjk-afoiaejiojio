//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 21
#define BUFFER_SIZE 512

int main(int argc, char *argv[]) {
    // Create a TCP socket
    int sockfd;
    struct sockaddr_in server_address;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Prompt user for FTP command
    printf("Enter FTP command: ");
    fgets(command, BUFFER_SIZE, stdin);

    // Send command to server
    int n = write(sockfd, command, strlen(command));
    if (n < 0) {
        perror("ERROR writing to socket");
        exit(EXIT_FAILURE);
    }

    // Receive response from server
    bzero(buffer, BUFFER_SIZE);
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("ERROR reading from socket");
        exit(EXIT_FAILURE);
    }
    buffer[n] = '\0';

    // Display response
    printf("Server response: %s\n", buffer);

    // Close socket
    close(sockfd);

    return 0;
}