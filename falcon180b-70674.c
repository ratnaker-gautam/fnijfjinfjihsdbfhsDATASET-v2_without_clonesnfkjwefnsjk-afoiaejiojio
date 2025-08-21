//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 4096
#define SERVER_IP "speedtest.net"
#define SERVER_PORT 80
#define DATA_SIZE 1048576 // 1 MB

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char *request = "GET /speedtest.php?size=1048576 HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n";
    char response[BUF_SIZE];
    double speed;

    if (argc!= 1) {
        fprintf(stderr, "Usage: %s\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("connect");
        close(sock);
        return 1;
    }

    send(sock, request, strlen(request), 0);

    memset(response, 0, BUF_SIZE);
    if (recv(sock, response, BUF_SIZE, 0) == -1) {
        perror("recv");
        close(sock);
        return 1;
    }

    close(sock);

    speed = atof(strstr(response, "speed:") + 7);

    printf("Internet Speed: %.2f Mbps\n", speed);

    return 0;
}