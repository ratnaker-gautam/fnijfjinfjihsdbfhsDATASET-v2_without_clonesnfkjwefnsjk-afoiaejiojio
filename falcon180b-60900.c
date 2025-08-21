//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110
#define POP3_USERNAME "username"
#define POP3_PASSWORD "password"

int main(void) {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    sprintf(send_buffer, "USER %s\r\n", POP3_USERNAME);
    send(sockfd, send_buffer, strlen(send_buffer), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    sprintf(send_buffer, "PASS %s\r\n", POP3_PASSWORD);
    send(sockfd, send_buffer, strlen(send_buffer), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    char command[BUFFER_SIZE];
    sprintf(command, "STAT\r\n");
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    char message_count[BUFFER_SIZE];
    strcpy(message_count, recv_buffer);
    int count = atoi(message_count);

    for (int i = 1; i <= count; i++) {
        sprintf(command, "RETR %d\r\n", i);
        send(sockfd, command, strlen(command), 0);
        recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

        FILE* fp = fopen("message.txt", "w");
        fprintf(fp, "%s", recv_buffer);
        fclose(fp);
    }

    close(sockfd);
    return 0;
}