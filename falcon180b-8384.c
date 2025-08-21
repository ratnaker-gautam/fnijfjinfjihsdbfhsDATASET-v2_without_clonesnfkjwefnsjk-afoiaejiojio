//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 143
#define USERNAME "yourusername"
#define PASSWORD "yourpassword"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char username[50] = USERNAME;
    char password[50] = PASSWORD;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "imap.gmail.com", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    char* response = "OK";
    while (strcmp(response, "OK")!= 0) {
        memset(buffer, 0, BUFFER_SIZE);
        send(sockfd, "* OK [CAPABILITY IMAP4rev1] \r\n", strlen("* OK [CAPABILITY IMAP4rev1] \r\n"), 0);
        recv(sockfd, buffer, BUFFER_SIZE, 0);
        response = strtok(buffer, " ");
    }

    printf("Successfully connected to server\n");
    char* welcome_msg = "IMAP4rev1";
    send(sockfd, "0 LOGIN \"" USERNAME "\" \"" PASSWORD "\"\r\n", strlen("0 LOGIN \"" USERNAME "\" \"" PASSWORD "\"\r\n"), 0);
    memset(buffer, 0, BUFFER_SIZE);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (strstr(buffer, welcome_msg)!= NULL) {
        printf("Logged in successfully\n");
    } else {
        printf("Login failed\n");
        exit(1);
    }

    return 0;
}