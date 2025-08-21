//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 21

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    struct sockaddr_in server;
    int sockfd;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("Error opening socket");

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0)
        error("Error connecting to server");

    printf("Enter your username: ");
    fgets(buffer, sizeof(buffer), stdin);
    send(sockfd, buffer, strlen(buffer), 0);

    printf("Enter your password: ");
    fgets(buffer, sizeof(buffer), stdin);
    send(sockfd, buffer, strlen(buffer), 0);

    while (1) {
        printf("> ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strncmp(buffer, "quit", 4) == 0) {
            send(sockfd, "quit", 4, 0);
            break;
        } else if (strncmp(buffer, "ls", 2) == 0) {
            send(sockfd, "ls", 2, 0);
            recv(sockfd, buffer, sizeof(buffer), 0);
            printf("%s", buffer);
        } else if (strncmp(buffer, "get", 3) == 0) {
            char filename[1024];
            printf("Enter the filename: ");
            fgets(filename, sizeof(filename), stdin);
            send(sockfd, filename, strlen(filename), 0);
            FILE *fp = fopen(filename, "w");
            while ((n = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
                fwrite(buffer, n, 1, fp);
            }
            fclose(fp);
            printf("File received.\n");
        } else if (strncmp(buffer, "put", 3) == 0) {
            char filename[1024];
            printf("Enter the filename: ");
            fgets(filename, sizeof(filename), stdin);
            FILE *fp = fopen(filename, "r");
            if (fp == NULL) {
                printf("File not found.\n");
                continue;
            }
            send(sockfd, filename, strlen(filename), 0);
            while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
                send(sockfd, buffer, n, 0);
            }
            fclose(fp);
            printf("File sent.\n");
        } else {
            printf("Invalid command.\n");
        }
    }

    close(sockfd);

    return 0;
}