//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 21
#define MAX_LINE 1024
#define USERNAME "anonymous"
#define PASSWORD "anonymous@"

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];
    char send_line[MAX_LINE];
    int n, len;
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    printf("Connected to FTP server\n");

    send(sockfd, "USER anonymous\r\n", strlen("USER anonymous\r\n"), 0);
    recv(sockfd, buffer, MAX_LINE, 0);

    printf("FTP server response: %s\n", buffer);

    send(sockfd, "PASS anonymous@\r\n", strlen("PASS anonymous@\r\n"), 0);
    recv(sockfd, buffer, MAX_LINE, 0);

    printf("FTP server response: %s\n", buffer);

    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
    recv(sockfd, buffer, MAX_LINE, 0);

    printf("FTP server response: %s\n", buffer);

    if (strstr(buffer, "150")) {
        fp = fopen("file.txt", "w");

        if (fp == NULL) {
            printf("Error opening file\n");
            exit(0);
        }

        send(sockfd, "RETR file.txt\r\n", strlen("RETR file.txt\r\n"), 0);

        recv(sockfd, buffer, MAX_LINE, 0);

        while (buffer[0]!= '\r') {
            fprintf(fp, "%s", buffer);
            recv(sockfd, buffer, MAX_LINE, 0);
        }

        fclose(fp);

        printf("File downloaded successfully\n");
    } else {
        printf("Directory not found\n");
    }

    close(sockfd);

    return 0;
}