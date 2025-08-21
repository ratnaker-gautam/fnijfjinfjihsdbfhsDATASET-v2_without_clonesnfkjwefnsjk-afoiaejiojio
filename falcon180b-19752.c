//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char *argv[])
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
        die("socket");

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(25);
    if (argc >= 2) {
        inet_pton(AF_INET, argv[1], &server.sin_addr);
    } else {
        inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    }

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1)
        die("connect");

    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        fgets(buffer, sizeof(buffer), stdin);
        send(sock, buffer, strlen(buffer), 0);
        if (strncmp(buffer, "QUIT", 4) == 0) {
            break;
        }
        memset(buffer, 0, sizeof(buffer));
        int n = recv(sock, buffer, sizeof(buffer), 0);
        if (n <= 0) {
            break;
        }
        printf("%s", buffer);
    }

    close(sock);
    return 0;
}