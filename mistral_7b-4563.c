//MISTRAL-7B DATASET v1.0 Category: Building a FTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT 21

typedef struct {
    int sockfd;
    struct sockaddr_in serv_addr;
} ftp_client;

void die(const char *msg) {
    perror(msg);
    exit(1);
}

void print_banner() {
    printf("\n---------------------------------------------------\n");
    printf("|                FTP Client v1.0                   |\n");
    printf("|                                               |\n");
    printf("|  Created by [Your Name] on [Date]              |\n");
    printf("|                                               |\n");
    printf("---------------------------------------------------\n");
}

ftp_client init_client() {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) die("Error opening socket");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0)
        die("Invalid address/ Address not supported");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        die("Connection Failed");

    return (ftp_client){sockfd, serv_addr};
}

void close_connection(ftp_client *client) {
    close(client->sockfd);
}

int main() {
    ftp_client ftp_clnt;
    char buffer[256];
    int n;

    print_banner();

    ftp_clnt = init_client();

    send(ftp_clnt.sockfd, "USER anonymous\r\n", 13, 0);
    recv(ftp_clnt.sockfd, buffer, 255, 0);
    printf("%s\n", buffer);

    send(ftp_clnt.sockfd, "PASS mypassword\r\n", 11, 0);
    recv(ftp_clnt.sockfd, buffer, 255, 0);
    printf("%s\n", buffer);

    send(ftp_clnt.sockfd, "TYPE I\r\n", 5, 0);
    recv(ftp_clnt.sockfd, buffer, 255, 0);
    printf("%s\n", buffer);

    send(ftp_clnt.sockfd, "LIST\r\n", 5, 0);

    while ((n = recv(ftp_clnt.sockfd, buffer, 255, 0)) > 0) {
        printf("%s", buffer);
    }

    close_connection(&ftp_clnt);

    return 0;
}