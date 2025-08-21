//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <time.h>

void send_email(char* from, char* to, char* subject, char* body) {
    struct sockaddr_in server_addr;
    int sockfd, n;
    char buffer[1024];

    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    char date[32];
    strftime(date, sizeof(date), "%a, %d %b %Y %H:%M:%S", now);

    bzero(buffer, sizeof(buffer));
    sprintf(buffer, "From: %s\r\nTo: %s\r\nSubject: %s\r\nDate: %s\r\n\r\n%s", from, to, subject, date, body);

    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("Error writing to socket");
        exit(1);
    }

    close(sockfd);
}

int main() {
    char from[256];
    char to[256];
    char subject[256];
    char body[1024];

    printf("Enter sender's email: ");
    fgets(from, sizeof(from), stdin);
    printf("Enter recipient's email: ");
    fgets(to, sizeof(to), stdin);
    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    printf("Enter email body: ");
    fgets(body, sizeof(body), stdin);

    send_email(from, to, subject, body);

    return 0;
}