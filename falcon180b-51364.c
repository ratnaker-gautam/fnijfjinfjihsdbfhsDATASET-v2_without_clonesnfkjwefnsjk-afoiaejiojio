//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>

#define BUF_SIZE 1024
#define SERVER_PORT 25
#define SERVER_ADDR "localhost"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];
    time_t t;
    char *ptr = NULL;
    FILE *fp;

    fp = fopen("message.txt", "r");
    if (fp == NULL) {
        printf("Error: Failed to open message file.\n");
        exit(1);
    }

    memset(send_buf, 0, BUF_SIZE);
    while ((fgets(send_buf, BUF_SIZE, fp))!= NULL) {
        strcat(send_buf, "\r\n");
    }

    fclose(fp);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error: Failed to create socket.\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Failed to connect to server.\n");
        exit(1);
    }

    time(&t);
    sprintf(send_buf, "HELO localhost %s\r\n", ctime(&t));
    send(sockfd, send_buf, strlen(send_buf), 0);

    while ((n = recv(sockfd, recv_buf, BUF_SIZE, 0)) > 0) {
        recv_buf[n] = '\0';
        printf("%s", recv_buf);
    }

    close(sockfd);

    return 0;
}