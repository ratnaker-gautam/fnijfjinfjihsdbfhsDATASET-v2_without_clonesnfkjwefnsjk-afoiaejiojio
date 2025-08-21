//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE], recv_buffer[BUFFER_SIZE];
    long int filesize = 0, totalsent = 0, totalrecv = 0;
    double speed = 0.0;

    if (argc!= 3) {
        printf("Usage:./client <server_ip> <file_path>\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(1);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);
    serv_addr.sin_port = htons(SERVER_PORT);

    connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    FILE *fp = fopen(argv[2], "rb");
    if (fp == NULL) {
        printf("Error: File does not exist\n");
        exit(1);
    }
    fseek(fp, 0, SEEK_END);
    filesize = ftell(fp);
    rewind(fp);

    while ((n = fread(send_buffer, sizeof(char), BUFFER_SIZE, fp)) > 0) {
        send(sockfd, send_buffer, n, 0);
        totalsent += n;
    }

    fclose(fp);
    close(sockfd);

    printf("Total Sent: %ld bytes\n", totalsent);

    return 0;
}