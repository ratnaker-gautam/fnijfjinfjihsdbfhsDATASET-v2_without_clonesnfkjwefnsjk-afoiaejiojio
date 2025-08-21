//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Connect to server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Could not create socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(21);
    inet_pton(AF_INET, "192.168.1.100", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Could not connect to server\n");
        exit(2);
    }

    printf("Connected to server\n");

    // Login
    send(sockfd, "USER test\r\n", strlen("USER test\r\n"), 0);
    send(sockfd, "PASS test\r\n", strlen("PASS test\r\n"), 0);

    // Change directory
    send(sockfd, "CWD /home/test\r\n", strlen("CWD /home/test\r\n"), 0);

    // List directory
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);

    // Read response
    memset(buffer, 0, BUFFER_SIZE);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Directory listing:\n%s", buffer);

    // Close connection
    close(sockfd);

    return 0;
}