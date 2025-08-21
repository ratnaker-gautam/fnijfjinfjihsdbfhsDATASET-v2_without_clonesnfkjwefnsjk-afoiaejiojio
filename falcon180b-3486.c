//Falcon-180B DATASET v1.0 Category: Email Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define EMAIL_SERVER "127.0.0.1"
#define EMAIL_PORT 25

struct email {
    char from[50];
    char to[50];
    char subject[100];
    char body[1000];
};

int main() {
    int sockfd, newsockfd, portno, clilen, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    struct email email;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    portno = EMAIL_PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(EMAIL_SERVER);
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        printf("Enter email information:\n");
        printf("From: ");
        fgets(email.from, 50, stdin);
        printf("To: ");
        fgets(email.to, 50, stdin);
        printf("Subject: ");
        fgets(email.subject, 100, stdin);
        printf("Body: ");
        fgets(email.body, 1000, stdin);

        strcat(buffer, "FROM: ");
        strcat(buffer, email.from);
        strcat(buffer, "\r\n");
        strcat(buffer, "TO: ");
        strcat(buffer, email.to);
        strcat(buffer, "\r\n");
        strcat(buffer, "SUBJECT: ");
        strcat(buffer, email.subject);
        strcat(buffer, "\r\n");
        strcat(buffer, "BODY: ");
        strcat(buffer, email.body);
        strcat(buffer, "\r\n");

        send(sockfd, buffer, strlen(buffer), 0);

        memset(buffer, 0, BUFFER_SIZE);
        n = recv(sockfd, buffer, BUFFER_SIZE, 0);
        buffer[n] = '\0';
        printf("Server response: %s", buffer);
    }

    close(sockfd);
    return 0;
}