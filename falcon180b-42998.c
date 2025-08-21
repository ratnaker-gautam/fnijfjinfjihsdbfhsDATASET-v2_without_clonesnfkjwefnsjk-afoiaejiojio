//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define POP3_PORT 110
#define MAX_LINE_LENGTH 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"
#define SERVER "pop.gmail.com"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_LENGTH];
    char username[50] = USERNAME;
    char password[50] = PASSWORD;
    char response[MAX_LINE_LENGTH];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr))!= 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send username and password
    sprintf(buffer, "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive server response
    if (recv(sockfd, response, MAX_LINE_LENGTH, 0) <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Server response: %s\n", response);

    // Close socket
    close(sockfd);

    return 0;
}