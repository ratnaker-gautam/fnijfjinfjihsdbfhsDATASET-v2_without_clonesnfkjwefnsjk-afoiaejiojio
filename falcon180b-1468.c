//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUF_SIZE 1024
#define PORT 21

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serveraddr;
    char *host = "localhost";
    char *user = "anonymous";
    char *pass = "anonymous@localhost";
    char buffer[BUF_SIZE];
    int bytes_received, bytes_sent;
    char *command = "LIST\r\n";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    inet_pton(AF_INET, host, &serveraddr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Login to server
    if (send(sockfd, user, strlen(user), 0) == -1) {
        printf("Error sending username\n");
        exit(1);
    }

    if (send(sockfd, pass, strlen(pass), 0) == -1) {
        printf("Error sending password\n");
        exit(1);
    }

    // Send command to server
    bytes_sent = send(sockfd, command, strlen(command), 0);
    if (bytes_sent == -1) {
        printf("Error sending command\n");
        exit(1);
    }

    // Receive response from server
    bytes_received = recv(sockfd, buffer, BUF_SIZE, 0);
    if (bytes_received == -1) {
        printf("Error receiving response\n");
        exit(1);
    }

    // Print response
    printf("%s\n", buffer);

    // Close socket
    close(sockfd);

    return 0;
}