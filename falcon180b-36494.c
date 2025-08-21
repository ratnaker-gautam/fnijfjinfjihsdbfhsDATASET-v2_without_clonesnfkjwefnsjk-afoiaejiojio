//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void get_input(char *buffer, int size) {
    char c;
    int i = 0;

    while (1) {
        c = getchar();
        if (c == '\n' || c == EOF) {
            break;
        }
        if (i >= size - 1) {
            printf("Input too long.\n");
            exit(1);
        }
        buffer[i++] = c;
    }
    buffer[i] = '\0';
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    printf("Welcome to the IMAP client!\n");

    get_input(buffer, BUFFER_SIZE);
    strcpy(server_addr.sin_zero, "");
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, buffer, &server_addr.sin_addr);
    server_addr.sin_port = htons(143);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Failed to create socket.\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Failed to connect to server.\n");
        exit(1);
    }

    printf("Connected to server.\n");

    while (1) {
        get_input(buffer, BUFFER_SIZE);
        send(sockfd, buffer, strlen(buffer), 0);
        memset(buffer, 0, BUFFER_SIZE);
        recv(sockfd, buffer, BUFFER_SIZE, 0);
        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}