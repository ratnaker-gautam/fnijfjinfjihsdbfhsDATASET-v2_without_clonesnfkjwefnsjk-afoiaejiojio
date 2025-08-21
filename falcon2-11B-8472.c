//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>

#define PORT 8080
#define BUFSIZE 1024
#define MAX_CONN 128

int main(int argc, char* argv[]) {
    int listenfd, connfd, rc, n;
    struct sockaddr_in servaddr, cliaddr;
    int opt = 1;
    pid_t childpid;

    char buf[BUFSIZE];
    char* filename = "example.html";
    FILE* fp;
    char* command = "curl -s --insecure -o - %s";

    if (argc > 1) {
        filename = argv[1];
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    bzero((char*)&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding");
        exit(1);
    }

    if (listen(listenfd, MAX_CONN) < 0) {
        perror("Error listening");
        exit(1);
    }

    while (1) {
        connfd = accept(listenfd, (struct sockaddr*)&cliaddr, (socklen_t*)&n);
        if (connfd < 0) {
            perror("Error accepting");
            exit(1);
        }

        printf("New connection from %s\n", inet_ntoa(cliaddr.sin_addr));

        char command[BUFSIZE];
        bzero(command, BUFSIZE);

        while ((n = read(connfd, buf, BUFSIZE)) > 0) {
            printf("Client request: %s\n", buf);
            if (strcmp(buf, "GET /") == 0) {
                snprintf(command, BUFSIZE, "GET %s HTTP/1.0\r\n", filename);
                write(connfd, command, strlen(command));
            } else if (strcmp(buf, "GET /")!= 0) {
                snprintf(command, BUFSIZE, "HTTP/1.0 200 OK\r\n");
                write(connfd, command, strlen(command));
                snprintf(command, BUFSIZE, "Content-Type: text/html\r\n");
                write(connfd, command, strlen(command));
                snprintf(command, BUFSIZE, "Connection: close\r\n\r\n");
                write(connfd, command, strlen(command));
            }
            printf("Proxy response: %s\n", buf);
        }
        close(connfd);
    }

    return 0;
}