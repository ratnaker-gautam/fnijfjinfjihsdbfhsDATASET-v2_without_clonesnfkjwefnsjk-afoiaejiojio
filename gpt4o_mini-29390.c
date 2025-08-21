//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define P_T 8080
#define BUF_SIZE 1024
#define H_T "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>"

void c_l(int a) {
    if (a < 0) {
        perror("Err:");
        exit(1);
    }
}

int main() {
    int s_f, c_f, r, len;
    struct sockaddr_in s_a, c_a;
    char buf[BUF_SIZE];

    s_f = socket(AF_INET, SOCK_STREAM, 0);
    c_l(s_f);

    memset(&s_a, 0, sizeof(s_a));
    s_a.sin_family = AF_INET;
    s_a.sin_addr.s_addr = INADDR_ANY;
    s_a.sin_port = htons(P_T);

    r = bind(s_f, (struct sockaddr *)&s_a, sizeof(s_a));
    c_l(r);

    r = listen(s_f, 5);
    c_l(r);

    printf("S: Listen on port %d\n", P_T);

    len = sizeof(c_a);
    while (1) {
        c_f = accept(s_f, (struct sockaddr *)&c_a, &len);
        c_l(c_f);

        memset(buf, 0, BUF_SIZE);
        r = recv(c_f, buf, BUF_SIZE - 1, 0);
        if (r > 0) {
            printf("S: Req:\n%s\n", buf);
            send(c_f, H_T, strlen(H_T), 0);
        }
        close(c_f);
    }

    close(s_f);
    return 0;
}