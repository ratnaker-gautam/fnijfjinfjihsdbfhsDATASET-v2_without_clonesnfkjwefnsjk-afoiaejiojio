//Falcon-180B DATASET v1.0 Category: Email Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 25
#define SERVER_NAME "localhost"

struct email {
    char from[100];
    char to[100];
    char subject[100];
    char body[1000];
};

int main() {
    int sockfd, newsockfd, portno, clilen, ret;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    struct email email;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    portno = SERVER_PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);
    serv_addr.sin_port = htons(portno);

    connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    printf("Connected to server\n");

    while (1) {
        printf("Enter command (send/quit): ");
        fgets(buffer, BUFFER_SIZE, stdin);
        if (strcmp(buffer, "send") == 0) {
            printf("Enter recipient email address: ");
            fgets(email.to, 100, stdin);
            printf("Enter subject: ");
            fgets(email.subject, 100, stdin);
            printf("Enter body (press enter to finish): ");
            fgets(email.body, 1000, stdin);

            email.body[strlen(email.body) - 1] = '\0'; // remove newline character

            strcpy(email.from, "sender@example.com");
            strcat(email.body, "\r\nFrom: sender@example.com");

            send(sockfd, &email, sizeof(email), 0);
            printf("Email sent\n");
        } else if (strcmp(buffer, "quit") == 0) {
            close(sockfd);
            exit(0);
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}