//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUF_SIZE 1024

int connectToIMAP(char *hostname, char *port) {
    int sockfd;
    struct sockaddr_in serverAddr;
    int optval = 1;
    int rv;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(atoi(port));
    serverAddr.sin_addr.s_addr = inet_addr(hostname);

    rv = connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    if (rv < 0) {
        perror("ERROR connecting to server");
        exit(1);
    }

    rv = setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    if (rv < 0) {
        perror("ERROR setting socket option");
        exit(1);
    }

    return sockfd;
}

int authenticateUser(char *username, char *password, int sockfd) {
    char buffer[MAX_BUF_SIZE];
    int rv;

    printf("Authenticating user...\n");
    sprintf(buffer, "LOGIN %s %s\r\n", username, password);
    rv = write(sockfd, buffer, strlen(buffer));
    if (rv < 0) {
        perror("ERROR writing to socket");
        exit(1);
    }

    printf("Waiting for server response...\n");
    rv = read(sockfd, buffer, MAX_BUF_SIZE);
    if (rv < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    printf("Server response: %s\n", buffer);
    if (strcmp(buffer, "OK")!= 0) {
        printf("Authentication failed.\n");
        exit(1);
    }

    return 0;
}

int checkInbox(int sockfd) {
    char buffer[MAX_BUF_SIZE];
    int rv;

    printf("Checking inbox...\n");
    rv = read(sockfd, buffer, MAX_BUF_SIZE);
    if (rv < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    printf("Server response: %s\n", buffer);

    return 0;
}

int logout(int sockfd) {
    char buffer[MAX_BUF_SIZE];
    int rv;

    printf("Logging out...\n");
    rv = write(sockfd, "QUIT\r\n", strlen("QUIT\r\n"));
    if (rv < 0) {
        perror("ERROR writing to socket");
        exit(1);
    }

    printf("Waiting for server response...\n");
    rv = read(sockfd, buffer, MAX_BUF_SIZE);
    if (rv < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    printf("Server response: %s\n", buffer);

    return 0;
}

int main() {
    char *hostname = "imap.example.com";
    char *port = "143";
    char *username = "john.doe";
    char *password = "password123";

    int sockfd;
    int rv;

    sockfd = connectToIMAP(hostname, port);
    if (sockfd < 0) {
        perror("ERROR connecting to server");
        exit(1);
    }

    rv = authenticateUser(username, password, sockfd);
    if (rv < 0) {
        perror("ERROR authenticating user");
        exit(1);
    }

    rv = checkInbox(sockfd);
    if (rv < 0) {
        perror("ERROR checking inbox");
        exit(1);
    }

    rv = logout(sockfd);
    if (rv < 0) {
        perror("ERROR logging out");
        exit(1);
    }

    return 0;
}