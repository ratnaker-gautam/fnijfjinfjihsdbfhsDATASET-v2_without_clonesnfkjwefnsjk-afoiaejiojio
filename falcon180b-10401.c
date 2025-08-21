//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUF_SIZE 1024
#define TRUE 1
#define FALSE 0
#define PORT 12345
#define TIMEOUT 5
#define MAX_ATTEMPTS 3

int main(int argc, char *argv[]) {
    int sockfd, ret;
    struct sockaddr_in server_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    int send_len, recv_len;
    int attempts = 0;
    int is_connected = FALSE;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    } else {
        is_connected = TRUE;
    }

    while (attempts < MAX_ATTEMPTS) {
        memset(send_buf, 0, BUF_SIZE);
        strcat(send_buf, "PING");
        send_len = strlen(send_buf);

        if (send(sockfd, send_buf, send_len, 0) == -1) {
            printf("Error sending data\n");
            exit(1);
        }

        memset(recv_buf, 0, BUF_SIZE);
        recv_len = recv(sockfd, recv_buf, BUF_SIZE, 0);

        if (recv_len <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        if (strcmp(recv_buf, "PONG") == 0) {
            printf("Server is active\n");
            break;
        }

        attempts++;
        sleep(TIMEOUT);
    }

    if (attempts == MAX_ATTEMPTS) {
        printf("Server is not responding\n");
    }

    close(sockfd);
    return 0;
}