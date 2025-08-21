//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 21
#define BUFSIZE 1024
#define MAX_CONN 1

int main(int argc, char *argv[]) {

    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[BUFSIZE];
    char *command = "USER anonymous";
    char *response = "331 anonymous okay, send password";
    char *password = "anonymous";
    char *command2 = "PASS ";
    char *response2 = "230 Login successful.";
    char *command3 = "SYST";
    char *response3 = "215 UNIX Type: L8";
    char *command4 = "TYPE I";
    char *response4 = "200 Switching to Binary mode.";
    char *command5 = "PASV";
    char *response5 = "227 Entering Passive Mode (192,168,0,123,2,237).";
    char *command6 = "LIST";
    char *response6 = "150 Here comes the directory listing.";

    if (argc!= 2) {
        printf("Usage: %s <hostname>", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    bzero(&serveraddr, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &serveraddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("Connected to %s\n", argv[1]);

    if (send(sockfd, command, strlen(command), 0) < 0) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, response, BUFSIZE, 0) < 0) {
        perror("recv");
        exit(1);
    }

    if (strcmp(response, response2) == 0) {
        printf("Login successful.\n");
    } else {
        printf("Invalid username or password.\n");
        exit(1);
    }

    if (send(sockfd, command3, strlen(command3), 0) < 0) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, response3, BUFSIZE, 0) < 0) {
        perror("recv");
        exit(1);
    }

    printf("UNIX Type: L8\n");

    if (send(sockfd, command4, strlen(command4), 0) < 0) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, response4, BUFSIZE, 0) < 0) {
        perror("recv");
        exit(1);
    }

    printf("Switching to Binary mode.\n");

    if (send(sockfd, command5, strlen(command5), 0) < 0) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, response5, BUFSIZE, 0) < 0) {
        perror("recv");
        exit(1);
    }

    printf("Entering Passive Mode (192,168,0,123,2,237).\n");

    bzero(buffer, BUFSIZE);

    if (send(sockfd, command6, strlen(command6), 0) < 0) {
        perror("send");
        exit(1);
    }

    if (recv(sockfd, buffer, BUFSIZE, 0) < 0) {
        perror("recv");
        exit(1);
    }

    printf("Listing directory %s:\n", argv[1]);

    printf("%s", buffer);

    return 0;
}