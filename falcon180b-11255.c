//Falcon-180B DATASET v1.0 Category: Firewall ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUF_SIZE 1024

void log_packet(char *msg, int len) {
    FILE *fp;
    char filename[20];
    sprintf(filename, "packet_%d.log", getpid());
    fp = fopen(filename, "a+");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }
    fwrite(msg, len, 1, fp);
    fclose(fp);
}

int main() {
    int sock, newsock, portno, clilen, i;
    socklen_t addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int childpid;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsock = accept(sock, (struct sockaddr *)&cli_addr, &clilen);

        if (newsock < 0) {
            perror("accept");
            exit(1);
        }

        childpid = fork();

        if (childpid == -1) {
            perror("fork");
            exit(1);
        } else if (childpid > 0) {
            close(newsock);
        } else {
            close(sock);

            while (1) {
                memset(buffer, 0, BUF_SIZE);
                i = read(newsock, buffer, BUF_SIZE);

                if (i <= 0) {
                    break;
                }

                log_packet(buffer, i);
                send(newsock, buffer, i, 0);
            }

            close(newsock);
            exit(0);
        }
    }

    return 0;
}