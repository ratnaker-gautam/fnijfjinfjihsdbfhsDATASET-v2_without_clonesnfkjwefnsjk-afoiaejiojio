//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>

#define MAX 1024
#define PORT 110
#define TRUE 1
#define FALSE 0
#define USERNAME "username"
#define PASSWORD "password"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[MAX];
    char username[MAX];
    char password[MAX];
    char sendbuffer[MAX];
    int flag = 0;

    printf("POP3 Client\n");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 0;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting to server\n");
        return 0;
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));
        printf("Server: %s", buffer);

        if (strstr(buffer, "USER")!= NULL) {
            printf("Enter username: ");
            fgets(username, MAX, stdin);
            send(sockfd, username, strlen(username), 0);
        }

        if (strstr(buffer, "PASS")!= NULL) {
            printf("Enter password: ");
            fgets(password, MAX, stdin);
            send(sockfd, password, strlen(password), 0);
        }

        if (strstr(buffer, "+OK")!= NULL) {
            flag = 1;
        }

        if (flag == 1) {
            printf("Enter command: ");
            fgets(sendbuffer, MAX, stdin);
            send(sockfd, sendbuffer, strlen(sendbuffer), 0);
            memset(buffer, 0, sizeof(buffer));
            n = read(sockfd, buffer, sizeof(buffer));
            printf("Server: %s", buffer);
        }
    }

    close(sockfd);
    return 0;
}