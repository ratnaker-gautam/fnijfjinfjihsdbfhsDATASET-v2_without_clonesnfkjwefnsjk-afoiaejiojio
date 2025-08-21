//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define BUFFER_SIZE 1024

void smtp_send(int sock, char *command) {
    char buf[BUFFER_SIZE];
    strcpy(buf, command);
    strcat(buf, "\r\n");
    send(sock, buf, strlen(buf), 0);
}

void smtp_recv(int sock, char *buf, int len) {
    char c;
    int i = 0;
    while (i < len) {
        if (recv(sock, &c, 1, 0) == 0) {
            buf[i] = '\0';
            break;
        }
        buf[i++] = c;
    }
}

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char send_buf[BUFFER_SIZE];
    char recv_buf[BUFFER_SIZE];

    if (argc!= 4) {
        printf("Usage: %s <from_email> <to_email> <subject>\n", argv[0]);
        return -1;
    }

    strcpy(send_buf, "HELO localhost\r\n");
    smtp_send(sock, send_buf);

    strcpy(send_buf, "MAIL FROM:<");
    strcat(send_buf, argv[1]);
    strcat(send_buf, ">\r\n");
    smtp_send(sock, send_buf);

    strcpy(send_buf, "RCPT TO:<");
    strcat(send_buf, argv[2]);
    strcat(send_buf, ">\r\n");
    smtp_send(sock, send_buf);

    strcpy(send_buf, "DATA\r\n");
    smtp_send(sock, send_buf);

    strcpy(send_buf, "Subject: ");
    strcat(send_buf, argv[3]);
    strcat(send_buf, "\r\n");
    smtp_send(sock, send_buf);

    strcpy(send_buf, "\r\n");
    smtp_send(sock, send_buf);

    smtp_recv(sock, recv_buf, BUFFER_SIZE);
    printf("Server response: %s\n", recv_buf);

    close(sock);
    return 0;
}