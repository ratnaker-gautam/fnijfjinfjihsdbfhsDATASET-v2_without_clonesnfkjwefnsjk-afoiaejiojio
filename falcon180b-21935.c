//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 21
#define BUF_SIZE 1024
#define USER "ftpuser"
#define PASS "ftppass"

int main() {
    int sd, n;
    struct sockaddr_in server;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    char *ptr;
    int flag = 0;
    char cmd[BUF_SIZE];

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(PORT);

    if (connect(sd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");
    printf("Enter username: ");
    scanf("%s", USER);
    send(sd, USER, strlen(USER), 0);
    recv(sd, recv_buf, BUF_SIZE, 0);
    printf("Enter password: ");
    scanf("%s", PASS);
    send(sd, PASS, strlen(PASS), 0);
    recv(sd, recv_buf, BUF_SIZE, 0);

    while (1) {
        printf("Enter command: ");
        fgets(cmd, BUF_SIZE, stdin);
        send(sd, cmd, strlen(cmd), 0);
        recv(sd, recv_buf, BUF_SIZE, 0);
        printf("%s\n", recv_buf);
        if (strstr(recv_buf, "220")!= NULL) {
            flag = 1;
        }
        if (flag == 1 && strstr(recv_buf, "230")!= NULL) {
            printf("Login successful\n");
        }
        if (flag == 1 && strstr(recv_buf, "226")!= NULL) {
            printf("Logout successful\n");
            break;
        }
    }

    close(sd);
    return 0;
}