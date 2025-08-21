//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>

void catchSIGINT(int sig)
{
    fprintf(stderr, "Caught SIGINT\n");
    exit(0);
}

void *serve(void *arg)
{
    struct sockaddr_in servaddr;
    int s, c, i, len;
    char buf[100];
    struct sockaddr_in cliaddr;

    if ((s = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8888);

    if (bind(s, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(s, 3) == -1) {
        perror("listen");
        exit(1);
    }

    for (;;) {
        len = sizeof(cliaddr);
        if ((c = accept(s, (struct sockaddr *)&cliaddr, &len)) == -1) {
            perror("accept");
            exit(1);
        }

        for (i = 0; i < 100; i++) {
            if (read(c, buf, 100) == -1) {
                perror("read");
                exit(1);
            }
            printf("Received: %s\n", buf);
            send(c, "Hello, World!", strlen("Hello, World!"), 0);
            send(c, "HTTP/1.1 200 OK\r\n\r\n", strlen("HTTP/1.1 200 OK\r\n\r\n"), 0);
            break;
        }
        close(c);
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    int i, opt;
    signal(SIGINT, catchSIGINT);
    while ((opt = getopt(argc, argv, "p:"))!= -1) {
        switch (opt) {
        case 'p':
            setvbuf(stdout, NULL, _IONBF, 0);
            break;
        default:
            fprintf(stderr, "Invalid option %c\n", optopt);
            exit(EXIT_FAILURE);
        }
    }

    if (fork() == 0) {
        if (setsid() == -1) {
            perror("setsid");
            exit(1);
        }
        if (chdir("/") == -1) {
            perror("chdir");
            exit(1);
        }
        if (fork() == 0) {
            if (execvp("./server", argv) == -1) {
                perror("execvp");
                exit(1);
            }
        }
    }

    if (serve(NULL) == NULL) {
        perror("serve");
        exit(1);
    }

    return 0;
}