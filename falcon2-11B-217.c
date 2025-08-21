//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 21
#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER_SIZE];
    char command[MAX_BUFFER_SIZE];
    char response[MAX_BUFFER_SIZE];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    // Send a command
    strcpy(command, "USER anonymous\r\n");
    send(sockfd, command, strlen(command), 0);

    // Read the response
    recv(sockfd, response, MAX_BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    // Send another command
    strcpy(command, "PASS password\r\n");
    send(sockfd, command, strlen(command), 0);

    // Read the response
    recv(sockfd, response, MAX_BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    // Send a third command
    strcpy(command, "MKD new_directory\r\n");
    send(sockfd, command, strlen(command), 0);

    // Read the response
    recv(sockfd, response, MAX_BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    // Close the socket
    close(sockfd);

    return 0;
}