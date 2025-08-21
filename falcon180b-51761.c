//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 587

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    if (argc < 2) {
        printf("Usage:./smtp_client <server_ip>\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error creating socket.\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server.\n");
        exit(1);
    }

    printf("Connected to server.\n");

    while (1) {
        printf("Enter command (HELO, MAIL FROM, RCPT TO, DATA, QUIT): ");
        fgets(buffer, BUFFER_SIZE, stdin);

        send(sockfd, buffer, strlen(buffer), 0);

        memset(buffer, 0, BUFFER_SIZE);
        len = recv(sockfd, buffer, BUFFER_SIZE, 0);

        printf("Server response: %s\n", buffer);

        if (strncmp(buffer, "220", 3) == 0) {
            continue;
        } else if (strncmp(buffer, "250", 3) == 0) {
            continue;
        } else if (strncmp(buffer, "354", 3) == 0) {
            continue;
        } else if (strncmp(buffer, "250", 3) == 0) {
            continue;
        } else if (strncmp(buffer, "221", 3) == 0) {
            break;
        } else {
            printf("Error: %s\n", buffer);
            exit(1);
        }
    }

    close(sockfd);
    return 0;
}