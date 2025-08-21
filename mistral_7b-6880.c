//MISTRAL-7B DATASET v1.0 Category: Building a FTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define BUF_SIZE 256

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int connect_ftp(const char *host, int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) die("socket");
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) die("connect");

    return sockfd;
}

void login_ftp(int sockfd, const char *user, const char *pass) {
    char cmd[BUF_SIZE];

    sprintf(cmd, "USER %s\r\n", user);
    write(sockfd, cmd, strlen(cmd));

    memset(cmd, 0, BUF_SIZE);
    read(sockfd, cmd, BUF_SIZE - 1);
    if (strstr(cmd, "530") || strstr(cmd, "421")) {
        die("Invalid username or server error.");
    }

    sprintf(cmd, "PASS %s\r\n", pass);
    write(sockfd, cmd, strlen(cmd));

    memset(cmd, 0, BUF_SIZE);
    read(sockfd, cmd, BUF_SIZE - 1);
    if (strstr(cmd, "530") || strstr(cmd, "421")) {
        die("Invalid password.");
    }
}

void get_file(int sockfd, const char *remotepath, const char *localpath) {
    char cmd[BUF_SIZE];

    sprintf(cmd, "RETR %s\r\n", remotepath);
    write(sockfd, cmd, strlen(cmd));

    FILE *fp = fopen(localpath, "wb");
    if (!fp) die("Couldn't open local file.");

    char buffer[BUF_SIZE];
    int bytes_received = 1;
    while (bytes_received > 0) {
        memset(buffer, 0, BUF_SIZE);
        bytes_received = recv(sockfd, buffer, BUF_SIZE - 1, 0);
        if (bytes_received > 0) {
            fwrite(buffer, bytes_received, 1, fp);
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <host> <username> <password> <file>\r\n", argv[0]);
        return EXIT_FAILURE;
    }

    int sockfd = connect_ftp(argv[1], 21);
    login_ftp(sockfd, argv[2], argv[3]);

    const char *remotepath = argv[5];
    const char *localpath = argv[6];

    get_file(sockfd, remotepath, localpath);

    close(sockfd);
    return EXIT_SUCCESS;
}