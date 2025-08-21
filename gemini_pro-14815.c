//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 110

int main() {
    // The Dali Llama's POP3 client
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Open a socket and connect to the POP3 server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        return -1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to server");
        return -1;
    }

    // Receive the welcome message from the server
    memset(buffer, 0, sizeof(buffer));
    recv(sockfd, buffer, 1024, 0);
    printf("%s", buffer);

    // Send the USER command
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "USER dali\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    recv(sockfd, buffer, 1024, 0);
    printf("%s", buffer);

    // Send the PASS command
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "PASS llama\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    recv(sockfd, buffer, 1024, 0);
    printf("%s", buffer);

    // Send the LIST command
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "LIST\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    recv(sockfd, buffer, 1024, 0);
    printf("%s", buffer);

    // Send the RETR command
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "RETR 1\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    recv(sockfd, buffer, 1024, 0);
    printf("%s", buffer);

    // Send the QUIT command
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    recv(sockfd, buffer, 1024, 0);
    printf("%s", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}