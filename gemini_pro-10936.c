//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#define oops(msg) {perror(msg); exit(1);}
#define BUFLEN 1024

int main(int argc, char *argv[]) {
    int sock_fd;
    struct sockaddr_in serv_addr;
    int serv_len;
    int portno;
    int n;
    char *host;
    char *user;
    char *pass;
    char buf[BUFLEN];
    int quit = 0;
    if (argc != 4) {
        printf("Usage: %s <hostname> <username> <password>", argv[0]);
        exit(1);
    }
    host = argv[1];
    user = argv[2];
    pass = argv[3];

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) oops("socket");

    serv_addr.sin_family = AF_INET;
    portno = 110;

    serv_addr.sin_port = htons(portno);

    if (inet_aton(host, &serv_addr.sin_addr) == 0) oops("inet_pton");

    if (connect(sock_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        oops("connect");

    n = read(sock_fd, buf, BUFLEN);
    if (n < 0) oops("read");
    printf("%s", buf);

    sprintf(buf, "USER %s\r\n", user);
    n = write(sock_fd, buf, strlen(buf));
    if (n < 0) oops("write");

    n = read(sock_fd, buf, BUFLEN);
    if (n < 0) oops("read");
    printf("%s", buf);

    sprintf(buf, "PASS %s\r\n", pass);
    n = write(sock_fd, buf, strlen(buf));
    if (n < 0) oops("write");

    while (!quit) {
        n = read(sock_fd, buf, BUFLEN);
        if (n < 0) oops("read");
        printf("%s", buf);
        if (strncmp(buf, "+OK", 3) == 0) {
            printf("\n> ");
            fgets(buf, BUFLEN, stdin);
            if (strncmp(buf, "QUIT", 4) == 0) {
                quit = 1;
                n = write(sock_fd, "QUIT\r\n", strlen("QUIT\r\n"));
                if (n < 0) oops("write");
            } else {
                n = write(sock_fd, buf, strlen(buf));
                if (n < 0) oops("write");
            }
        }
    }
    close(sock_fd);
    return 0;
 }