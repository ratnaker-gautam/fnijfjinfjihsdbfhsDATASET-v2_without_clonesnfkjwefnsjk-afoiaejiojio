//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[MAX_BUFFER_SIZE];
    char command[MAX_BUFFER_SIZE];

    // Connect to the server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Send command
    sprintf(command, "USER anonymous\r\n");
    n = write(sockfd, command, strlen(command));
    if (n < 0) {
        perror("ERROR sending command");
        exit(1);
    }

    sprintf(command, "PASS anonymous@\r\n");
    n = write(sockfd, command, strlen(command));
    if (n < 0) {
        perror("ERROR sending command");
        exit(1);
    }

    sprintf(command, "PWD\r\n");
    n = write(sockfd, command, strlen(command));
    if (n < 0) {
        perror("ERROR sending command");
        exit(1);
    }

    // Read response
    memset(buffer, 0, MAX_BUFFER_SIZE);
    n = read(sockfd, buffer, MAX_BUFFER_SIZE);
    if (n < 0) {
        perror("ERROR reading response");
        exit(1);
    }

    // Print response
    printf("%s\n", buffer);

    // Close socket
    close(sockfd);

    return 0;
}