//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;
    char send_buffer[MAX], recv_buffer[MAX];
    int addrlen = sizeof(cli_addr);

    if (argc!= 4) {
        fprintf(stderr, "Usage: %s <IP Address> <Username> <Password>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        fprintf(stderr, "Error opening socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "Error connecting to server\n");
        exit(1);
    }

    sprintf(send_buffer, "USER %s\r\n", argv[2]);
    valread = send(sockfd, send_buffer, strlen(send_buffer), 0);

    sprintf(send_buffer, "PASS %s\r\n", argv[3]);
    valread = send(sockfd, send_buffer, strlen(send_buffer), 0);

    while (1) {
        memset(recv_buffer, 0, sizeof(recv_buffer));
        valread = recv(sockfd, recv_buffer, MAX, 0);

        if (valread <= 0) {
            break;
        }

        printf("%s", recv_buffer);
    }

    close(sockfd);

    return 0;
}