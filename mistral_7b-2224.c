//MISTRAL-7B DATASET v1.0 Category: Building a POP3 Client ; Style: minimalist
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *host;
    char buffer[BUFFER_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <server>\n", argv[0]);
        exit(1);
    }

    host = argv[1];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        die("socket");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0)
        die("Invalid address/ Address not supported");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        die("Connection Failed");

    write(sockfd, "+OK POP3d\r\n", 12);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int len = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (len <= 0) {
            if (len < 0)
                perror("Error reading from socket");
            break;
        }
        printf("%s", buffer);

        if (strncmp(buffer, "+OK", 3) == 0) {
            char command[32];
            printf("Enter command: ");
            scanf("%s", command);
            write(sockfd, command, strlen(command) + 1);
        }
    }

    close(sockfd);
    return 0;
}