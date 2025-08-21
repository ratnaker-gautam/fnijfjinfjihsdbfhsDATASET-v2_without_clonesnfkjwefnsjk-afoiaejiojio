//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define PORT 21
#define BUF_SIZE 1024

int main(int argc, char** argv) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char send_line[MAX_LINE], recv_line[MAX_LINE];
    FILE* fp;
    char* mode = "RETR";

    // Connect to server
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Login to server
    send(sockfd, "USER anonymous\r\n", strlen("USER anonymous\r\n"), 0);
    send(sockfd, "PASS anonymous\r\n", strlen("PASS anonymous\r\n"), 0);

    // Retrieve file
    fp = fopen("file.txt", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    send(sockfd, mode, strlen(mode), 0);
    send(sockfd, "file.txt\r\n", strlen("file.txt\r\n"), 0);

    while (recv(sockfd, recv_line, BUF_SIZE, 0) > 0) {
        if (strstr(recv_line, "226")!= NULL) {
            printf("Transfer Complete!\n");
            break;
        }
        fwrite(recv_line, strlen(recv_line), 1, fp);
    }

    fclose(fp);
    close(sockfd);

    return 0;
}