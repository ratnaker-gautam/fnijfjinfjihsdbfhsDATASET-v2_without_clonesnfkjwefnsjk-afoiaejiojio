//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    if (argc!= 4) {
        printf("Usage: %s <server> <username> <password>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    sprintf(buffer, "USER %s\r\n", argv[2]);
    write(sockfd, buffer, strlen(buffer));
    n = read(sockfd, buffer, BUFFER_SIZE);
    buffer[n] = '\0';
    printf("Server response: %s", buffer);

    sprintf(buffer, "PASS %s\r\n", argv[3]);
    write(sockfd, buffer, strlen(buffer));
    n = read(sockfd, buffer, BUFFER_SIZE);
    buffer[n] = '\0';
    printf("Server response: %s", buffer);

    close(sockfd);
    return 0;
}