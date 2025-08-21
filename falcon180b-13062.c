//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define PORT 21
#define SERVER "localhost"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    char *username = "anonymous";
    char *password = "anonymous@example.com";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");
    sprintf(send_buf, "USER %s\r\n", username);
    send(sockfd, send_buf, strlen(send_buf), 0);

    while (1) {
        memset(recv_buf, 0, BUF_SIZE);
        int bytes_received = recv(sockfd, recv_buf, BUF_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }
        printf("Received: %s", recv_buf);

        if (strstr(recv_buf, "220")!= NULL) {
            sprintf(send_buf, "PASS %s\r\n", password);
            send(sockfd, send_buf, strlen(send_buf), 0);
        } else if (strstr(recv_buf, "230")!= NULL) {
            printf("Logged in\n");
        } else if (strstr(recv_buf, "200")!= NULL) {
            printf("Command successful\n");
        } else if (strstr(recv_buf, "550")!= NULL) {
            printf("Command failed\n");
        }
    }

    close(sockfd);
    return 0;
}