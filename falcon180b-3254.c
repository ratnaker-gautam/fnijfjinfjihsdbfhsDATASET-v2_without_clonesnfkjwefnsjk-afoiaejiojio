//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define SERVER "pop.gmail.com"
#define PORT 110
#define USER "yourusername"
#define PASS "yourpassword"
#define TIMEOUT 10

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char *username = USER;
    char *password = PASS;
    char *response;
    int response_len;
    int bytes_received;
    int i;
    fd_set readfds;
    struct timeval tv;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    printf("Connected to %s:%d\n", SERVER, PORT);

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);
        tv.tv_sec = TIMEOUT;
        tv.tv_usec = 0;

        if (select(sock + 1, &readfds, NULL, NULL, &tv) == -1) {
            perror("select");
            return 1;
        }

        bytes_received = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            perror("recv");
            return 1;
        }

        buffer[bytes_received] = '\0';
        response = strstr(buffer, "+OK");
        if (response!= NULL) {
            response_len = strlen(response);
            printf("Server response: %.*s\n", response_len, response);
        } else {
            printf("Server response: %s\n", buffer);
        }
    }

    close(sock);
    return 0;
}