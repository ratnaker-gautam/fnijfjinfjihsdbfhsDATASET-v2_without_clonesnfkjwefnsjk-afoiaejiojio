//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 21
#define MAX_LINE 4096

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int n;
    char buffer[MAX_LINE];
    char *command = "USER anonymous\r\n";
    char *password = "anonymous@anonymous.org\r\n";
    char *prompt = "331\r\n";
    char *message = "230 Login successful.\r\n";

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect error");
        exit(1);
    }

    while (1) {
        bzero(buffer, MAX_LINE);
        n = read(sockfd, buffer, MAX_LINE);
        printf("%s", buffer);

        if (strcmp(buffer, prompt) == 0) {
            write(sockfd, password, strlen(password));
            printf("%s", message);
        }

        bzero(buffer, MAX_LINE);
        n = read(sockfd, buffer, MAX_LINE);
        printf("%s", buffer);

        if (strcmp(buffer, message) == 0) {
            write(sockfd, command, strlen(command));
            printf("%s", prompt);
        }

        bzero(buffer, MAX_LINE);
        n = read(sockfd, buffer, MAX_LINE);
        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}