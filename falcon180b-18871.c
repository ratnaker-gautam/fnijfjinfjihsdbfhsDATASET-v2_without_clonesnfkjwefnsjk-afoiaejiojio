//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024
#define SMTP_PORT 25

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *server_ip;
    char *username;
    char *password;
    char *to_email;
    char *subject;
    char *message;
    char buffer[MAX_LINE_LENGTH];
    int nbytes;
    FILE *fp;

    if (argc!= 7) {
        printf("Usage: %s <server_ip> <username> <password> <to_email> <subject> <message_file>\n", argv[0]);
        return 1;
    }

    server_ip = argv[1];
    username = argv[2];
    password = argv[3];
    to_email = argv[4];
    subject = argv[5];
    message = argv[6];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Failed to connect to server\n");
        close(sockfd);
        return 1;
    }

    fp = fopen(message, "r");
    if (fp == NULL) {
        printf("Error: Failed to open message file\n");
        close(sockfd);
        return 1;
    }

    fprintf(stdout, "220 %s ESMTP %s\r\n", server_ip, "SMTP Server");

    while ((nbytes = fread(buffer, 1, MAX_LINE_LENGTH, fp)) > 0) {
        fwrite(buffer, 1, nbytes, stdout);
    }

    fprintf(stdout, ".\r\n");

    if (fclose(fp)!= 0) {
        printf("Error: Failed to close message file\n");
        close(sockfd);
        return 1;
    }

    return 0;
}