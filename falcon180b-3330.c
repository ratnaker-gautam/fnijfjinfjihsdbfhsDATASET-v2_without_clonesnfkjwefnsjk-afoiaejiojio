//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1024
#define POP3_PORT 110
#define USERNAME "user"
#define PASSWORD "password"

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE_LENGTH];
    char command[MAX_LINE_LENGTH];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set up server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(POP3_PORT);

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    // Authenticate with server
    sprintf(command, "USER %s\r\n", USERNAME);
    send(sockfd, command, strlen(command), 0);
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        printf("Error receiving response\n");
        return 1;
    }
    printf("Server response: %s\n", buffer);

    sprintf(command, "PASS %s\r\n", PASSWORD);
    send(sockfd, command, strlen(command), 0);
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        printf("Error receiving response\n");
        return 1;
    }
    printf("Server response: %s\n", buffer);

    // Retrieve list of messages
    sprintf(command, "LIST\r\n");
    send(sockfd, command, strlen(command), 0);
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        printf("Error receiving response\n");
        return 1;
    }
    printf("Server response: %s\n", buffer);

    // Retrieve message content
    int message_num = 1;
    sprintf(command, "RETR %d\r\n", message_num);
    send(sockfd, command, strlen(command), 0);
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        printf("Error receiving response\n");
        return 1;
    }
    printf("Server response: %s\n", buffer);

    // Close connection
    close(sockfd);

    return 0;
}