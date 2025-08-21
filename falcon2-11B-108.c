//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110

int main(int argc, char *argv[]) {
    int socket_fd;
    struct sockaddr_in server_addr;
    char buf[1024];
    char user[16] = "username";
    char pass[16] = "password";

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("mail.example.com");

    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("Username: ");
    fgets(buf, sizeof(buf), stdin);
    send(socket_fd, buf, strlen(buf), 0);

    printf("Password: ");
    fgets(buf, sizeof(buf), stdin);
    send(socket_fd, buf, strlen(buf), 0);

    if (recv(socket_fd, buf, sizeof(buf), 0) <= 0) {
        perror("recv");
        exit(1);
    }

    printf("Authenticated\n");

    if (send(socket_fd, "LIST\r\n", strlen("LIST\r\n"), 0) < 0) {
        perror("send");
        exit(1);
    }

    if (recv(socket_fd, buf, sizeof(buf), 0) <= 0) {
        perror("recv");
        exit(1);
    }

    printf("Message count: %s\n", buf);

    close(socket_fd);
    return 0;
}