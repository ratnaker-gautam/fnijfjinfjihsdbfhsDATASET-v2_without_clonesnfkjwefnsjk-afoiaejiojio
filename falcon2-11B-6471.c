//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <netinet/tcp.h>
#include <unistd.h>

#define SERVER_IP "192.168.0.1"
#define SERVER_PORT 25
#define DNS_SERVER_IP "8.8.8.8"
#define DNS_SERVER_PORT 53
#define RECIPIENT_EMAIL "example@example.com"

int main() {
    int server_fd, client_fd, i;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    printf("Enter email content:\n");
    fgets(buffer, sizeof(buffer), stdin);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    i = send(server_fd, buffer, strlen(buffer), 0);
    if (i == -1) {
        perror("send");
        exit(1);
    }

    printf("Sending email...\n");
    sleep(5);

    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == -1) {
        perror("socket");
        exit(1);
    }

    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(DNS_SERVER_PORT);
    client_addr.sin_addr.s_addr = inet_addr(DNS_SERVER_IP);

    if (connect(client_fd, (struct sockaddr*)&client_addr, sizeof(client_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    i = send(client_fd, RECIPIENT_EMAIL, strlen(RECIPIENT_EMAIL), 0);
    if (i == -1) {
        perror("send");
        exit(1);
    }

    i = recv(client_fd, buffer, sizeof(buffer), 0);
    if (i == -1) {
        perror("recv");
        exit(1);
    }

    printf("MX records: %s\n", buffer);
    close(server_fd);
    close(client_fd);

    return 0;
}