//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21
#define MAX_DATA_SIZE 1024

void ftp_connect(int *sockfd, struct sockaddr_in *serv_addr) {
    if ((*sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    serv_addr->sin_family = AF_INET;
    serv_addr->sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr->sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    if (connect(*sockfd, (struct sockaddr *)serv_addr, sizeof(*serv_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }
}

void ftp_login(int sockfd) {
    char username[MAX_DATA_SIZE];
    char password[MAX_DATA_SIZE];
    char buffer[MAX_DATA_SIZE];

    printf("Username: ");
    fgets(username, MAX_DATA_SIZE, stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Password: ");
    fgets(password, MAX_DATA_SIZE, stdin);
    password[strcspn(password, "\n")] = '\0';

    sprintf(buffer, "USER %s", username);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, buffer, MAX_DATA_SIZE, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    if (atoi(buffer) != 331) {
        printf("Error: %s\n", buffer);
        exit(EXIT_FAILURE);
    }

    sprintf(buffer, "PASS %s", password);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, buffer, MAX_DATA_SIZE, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    if (atoi(buffer) != 230) {
        printf("Error: %s\n", buffer);
        exit(EXIT_FAILURE);
    }
}

void ftp_list(int sockfd) {
    char buffer[MAX_DATA_SIZE];

    if (send(sockfd, "LIST\n", strlen("LIST\n"), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    while (recv(sockfd, buffer, MAX_DATA_SIZE, 0) > 0) {
        printf("%s", buffer);
    }

    if (errno != 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
}

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;

    ftp_connect(&sockfd, &serv_addr);

    ftp_login(sockfd);

    ftp_list(sockfd);

    close(sockfd);

    return EXIT_SUCCESS;
}