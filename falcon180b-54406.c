//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "pop3.gmail.com"
#define PORT 110
#define USER "username"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buff[1024], recv_buff[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection failed\n");
        exit(1);
    }

    printf("Connected to %s on port %d\n", SERVER, PORT);

    sprintf(send_buff, "USER %s\r\n", USER);
    send(sockfd, send_buff, strlen(send_buff), 0);

    recv(sockfd, recv_buff, sizeof(recv_buff), 0);

    printf("Received: %s", recv_buff);

    sprintf(send_buff, "PASS %s\r\n", PASS);
    send(sockfd, send_buff, strlen(send_buff), 0);

    recv(sockfd, recv_buff, sizeof(recv_buff), 0);

    printf("Received: %s", recv_buff);

    close(sockfd);

    return 0;
}