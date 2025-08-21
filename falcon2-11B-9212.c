//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110
#define SERVER_ADDR "localhost"
#define BUFF_SIZE 1024

void handle_error(const char* msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

int main(void) {
    int sockfd, ret;
    struct sockaddr_in server_addr;
    char buffer[BUFF_SIZE] = {0};
    int n;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        handle_error("Failed to create socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid server address");
    }

    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        handle_error("Failed to connect to server");
    }

    printf("Connected to server\n");
    while (1) {
        n = read(sockfd, buffer, BUFF_SIZE);
        if (n <= 0) {
            handle_error("Error reading from socket");
        }
        printf("%s\n", buffer);

        n = write(sockfd, "USER foo\r\n", 9);
        if (n == -1) {
            handle_error("Error writing to socket");
        }

        n = write(sockfd, "PASS bar\r\n", 9);
        if (n == -1) {
            handle_error("Error writing to socket");
        }

        n = write(sockfd, "QUIT\r\n", 6);
        if (n == -1) {
            handle_error("Error writing to socket");
        }
    }

    return 0;
}