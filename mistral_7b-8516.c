//MISTRAL-7B DATASET v1.0 Category: Building a FTP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER "127.0.0.1"
#define PORT 21

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(void) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char *cmds[] = {
        "USER anonymous",
        "PASS your_password",
        "TYPE A",
        "MODE S",
        "RETR file_to_download",
        "QUIT",
        NULL
    };
    size_t n;
    char buf[4096];
    ssize_t bytes_received;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        die("socket: ");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        die("connect: ");

    for (const char **cmd = cmds; *cmd; cmd++) {
        write(sockfd, *cmd, strlen(*cmd) + 1);
        n = read(sockfd, buf, sizeof(buf) - 1);
        if (n > 0) {
            buf[n] = '\0';
            printf("%s", buf);
        }
    }

    while ((bytes_received = recv(sockfd, buf, sizeof(buf), 0)) > 0)
        printf("%s", buf);

    close(sockfd);
    return EXIT_SUCCESS;
}