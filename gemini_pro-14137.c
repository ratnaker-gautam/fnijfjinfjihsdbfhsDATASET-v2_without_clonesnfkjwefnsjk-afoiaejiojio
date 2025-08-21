//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the FTP commands
#define USER "USER"
#define PASS "PASS"
#define CWD  "CWD"
#define LIST "LIST"
#define RETR "RETR"

// Define the FTP server information
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 21

// Define the maximum size of the buffer
#define MAX_BUFFER_SIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the FTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the welcome message from the FTP server
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send the USER command to the FTP server
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "%s anonymous\r\n", USER);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send the PASS command to the FTP server
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "%s anonymous@\r\n", PASS);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send the CWD command to the FTP server
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "%s /pub/\r\n", CWD);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send the LIST command to the FTP server
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "%s\r\n", LIST);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server
    memset(buffer, 0, sizeof(buffer));
    while (recv(sockfd, buffer, sizeof(buffer), 0) > 0) {
        printf("%s", buffer);
    }

    // Send the RETR command to the FTP server
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "%s README.md\r\n", RETR);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server
    memset(buffer, 0, sizeof(buffer));
    while (recv(sockfd, buffer, sizeof(buffer), 0) > 0) {
        printf("%s", buffer);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}