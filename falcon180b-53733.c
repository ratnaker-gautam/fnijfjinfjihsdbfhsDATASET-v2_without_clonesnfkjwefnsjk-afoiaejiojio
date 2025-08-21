//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define SERVER "localhost"
#define PORT 80

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char request[MAX_LINE];
    char response[MAX_LINE];
    int ret;

    if (argc < 3) {
        printf("Usage: %s <method> <path>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Could not create socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Could not connect to server\n");
        close(sock);
        return 1;
    }

    snprintf(request, MAX_LINE, "%s %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\nContent-Length: 0\r\n\r\n", argv[1], argv[2], SERVER);

    ret = send(sock, request, strlen(request), 0);
    if (ret == -1) {
        printf("Error: Could not send request\n");
        close(sock);
        return 1;
    }

    memset(response, 0, MAX_LINE);
    ret = recv(sock, response, MAX_LINE, 0);
    if (ret == -1) {
        printf("Error: Could not receive response\n");
        close(sock);
        return 1;
    }

    printf("Response:\n%s", response);

    close(sock);
    return 0;
}