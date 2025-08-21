//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 21
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    char *server_ip, *filename;
    int sockfd, n;
    char buf[BUFSIZE];

    if (argc != 3) {
        printf("Usage: %s <server_ip> <filename>\n", argv[0]);
        return 1;
    }

    server_ip = argv[1];
    filename = argv[2];

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // send FTP command
    n = snprintf(buf, BUFSIZE, "USER anonymous\r\n");
    if (n < 0) {
        perror("snprintf");
        return 1;
    }
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "PASS anonymous@\r\n");
    if (n < 0) {
        perror("snprintf");
        return 1;
    }
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "CWD /files\r\n");
    if (n < 0) {
        perror("snprintf");
        return 1;
    }
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "TYPE I\r\n");
    if (n < 0) {
        perror("snprintf");
        return 1;
    }
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "PASV\r\n");
    if (n < 0) {
        perror("snprintf");
        return 1;
    }
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "RETR %s\r\n", filename);
    if (n < 0) {
        perror("snprintf");
        return 1;
    }
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, BUFSIZE, 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    printf("Received response: %s\n", buf);

    close(sockfd);

    return 0;
}