//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER_PORT 110
#define MAX_LINE_LENGTH 1024
#define USERNAME "username"
#define PASSWORD "password"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_LENGTH];
    char *response;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Unable to create socket\n");
        exit(1);
    }

    // Connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Unable to connect to server\n");
        exit(1);
    }

    // Send USER command
    sprintf(buffer, "USER %s\r\n", USERNAME);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send PASS command
    sprintf(buffer, "PASS %s\r\n", PASSWORD);
    send(sockfd, buffer, strlen(buffer), 0);

    // Read server response
    memset(buffer, 0, MAX_LINE_LENGTH);
    response = fgets(buffer, MAX_LINE_LENGTH, stdin);

    // Check for successful login
    if (strncmp(response, "+OK", 3)!= 0) {
        printf("Error: Login failed\n");
        exit(1);
    }

    // Send STAT command
    sprintf(buffer, "STAT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Read server response
    memset(buffer, 0, MAX_LINE_LENGTH);
    response = fgets(buffer, MAX_LINE_LENGTH, stdin);

    // Print number of messages and size of first message
    printf("Number of messages: %s\n", strtok(response, " "));
    printf("Size of first message: %s\n", strtok(NULL, " "));

    // Close socket
    close(sockfd);

    return 0;
}