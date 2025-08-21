//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define MAX 100

int main() {
    int sock, newsock, portno, clilen, i, val, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        printf("socket failed\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    listen(sock, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsock = accept(sock, (struct sockaddr *)&cli_addr, &clilen);

        if (newsock < 0) {
            printf("accept failed\n");
            exit(0);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        sd = socket(AF_INET, SOCK_STREAM, 0);

        if (sd < 0) {
            printf("socket failed\n");
            exit(0);
        }

        bzero(&serv_addr, sizeof(serv_addr));

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");
        serv_addr.sin_port = htons(1234);

        if (connect(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            printf("connect failed\n");
            exit(0);
        }

        while (1) {
            val = read(newsock, buffer, MAX);

            if (val <= 0) {
                printf("Read failed\n");
                exit(0);
            }

            write(sd, buffer, val);

            if (val == 0) {
                break;
            }
        }

        close(newsock);
        close(sd);
    }

    return 0;
}