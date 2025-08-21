//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <time.h>
#include <pthread.h>

int main() {
    int server_fd, portno;
    struct sockaddr_in serv_addr;
    char *hostname = "localhost";
    char *filename = "test.txt";
    char *command = "PUT ";

    if (access("test.txt", F_OK) == -1) {
        printf("File not found\n");
        return 1;
    }

    portno = 21;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        return 1;
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        return 1;
    }

    if (connect(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        return 1;
    }

    printf("Connected to FTP server\n");

    if (send(server_fd, command, strlen(command), 0) < 0) {
        perror("send failed");
        return 1;
    }

    if (send(server_fd, filename, strlen(filename), 0) < 0) {
        perror("send failed");
        return 1;
    }

    if (recv(server_fd, filename, sizeof(filename), 0) < 0) {
        perror("recv failed");
        return 1;
    }

    printf("File received\n");

    if (send(server_fd, command, strlen(command), 0) < 0) {
        perror("send failed");
        return 1;
    }

    if (send(server_fd, filename, strlen(filename), 0) < 0) {
        perror("send failed");
        return 1;
    }

    if (recv(server_fd, filename, sizeof(filename), 0) < 0) {
        perror("recv failed");
        return 1;
    }

    printf("File received\n");

    if (send(server_fd, "QUIT\r\n", strlen("QUIT\r\n"), 0) < 0) {
        perror("send failed");
        return 1;
    }

    close(server_fd);
    return 0;
}