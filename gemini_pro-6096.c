//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netdb.h>

#define SOCKNAME "mysock"

int main(void) {
    int sock, newsock;
    struct sockaddr_un addr;
    char buf[1024];
    pid_t pid;

    sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKNAME);

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        newsock = accept(sock, NULL, NULL);
        if (newsock == -1) {
            perror("accept");
            exit(1);
        }

        pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        }

        if (pid == 0) {
            close(sock);
            while (1) {
                if (recv(newsock, buf, sizeof(buf), 0) == -1) {
                    perror("recv");
                    exit(1);
                }

                printf("Received: %s", buf);

                if (strcmp(buf, "exit\n") == 0) {
                    break;
                }

                if (send(newsock, buf, strlen(buf), 0) == -1) {
                    perror("send");
                    exit(1);
                }
            }

            close(newsock);
            exit(0);
        } else {
            close(newsock);
        }
    }

    close(sock);
    return 0;
}