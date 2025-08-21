//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define BUFFER_SIZE 4096

int main(int argc, char **argv) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char *message = "Hello, World! ";
    char buffer[BUFFER_SIZE];

    if (argc < 2) {
        printf("Usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    printf("Connecting to %s...\n", argv[1]);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        n = read(sockfd, buffer, BUFFER_SIZE);
        if (n <= 0) {
            printf("Error reading from server\n");
            exit(1);
        }

        printf("Received: %s", buffer);

        if (strstr(buffer, "220")!= NULL) {
            send(sockfd, message, strlen(message), 0);
        }

        if (strstr(buffer, "250")!= NULL) {
            printf("Message sent successfully\n");
            break;
        }
    }

    close(sockfd);
    return 0;
}