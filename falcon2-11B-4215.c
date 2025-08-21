//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_DATA 1024

void send_data(char* data, int length, int fd) {
    char buffer[MAX_DATA];
    sprintf(buffer, "Sending %s to fd %d\n", data, fd);
    write(fd, buffer, strlen(buffer));
}

void pop3_client(char* hostname, int port, int fd) {
    int sockfd;
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    servaddr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    printf("Connected to POP3 server\n");

    send_data("USER username\r\n", strlen("USER username\r\n"), fd);
    send_data("PASS password\r\n", strlen("PASS password\r\n"), fd);
    send_data("STAT\r\n", strlen("STAT\r\n"), fd);

    char buffer[MAX_DATA];
    read(fd, buffer, MAX_DATA);
    printf("Server response: %s\n", buffer);

    send_data("TOP\r\n", strlen("TOP\r\n"), fd);
    read(fd, buffer, MAX_DATA);
    printf("Server response: %s\n", buffer);

    send_data("LIST\r\n", strlen("LIST\r\n"), fd);
    read(fd, buffer, MAX_DATA);
    printf("Server response: %s\n", buffer);

    send_data("RETR 1\r\n", strlen("RETR 1\r\n"), fd);
    read(fd, buffer, MAX_DATA);
    printf("Server response: %s\n", buffer);

    send_data("DELE 1\r\n", strlen("DELE 1\r\n"), fd);
    read(fd, buffer, MAX_DATA);
    printf("Server response: %s\n", buffer);

    send_data("QUIT\r\n", strlen("QUIT\r\n"), fd);
    read(fd, buffer, MAX_DATA);
    printf("Server response: %s\n", buffer);
}

void pop3_client_disconnect(int fd) {
    close(fd);
}

int main() {
    char* hostname = "pop3.example.com";
    int port = 110;
    int fd;

    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    pop3_client(hostname, port, fd);
    pop3_client_disconnect(fd);
    pop3_client_disconnect(fd);
    close(fd);

    return 0;
}