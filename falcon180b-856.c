//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/select.h>

#define BUFFER_SIZE 1024
#define SERVER "127.0.0.1"
#define PORT 110
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main(int argc, char *argv[]) {
    int sockfd, retval, timeout = 10;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    char *cptr;
    FILE *fp;
    int n;
    fd_set readfds;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: socket() failed\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    retval = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (retval == -1) {
        printf("Error: connect() failed\n");
        exit(1);
    }

    printf("Connected to %s:%d\n", SERVER, PORT);

    snprintf(command, BUFFER_SIZE, "USER %s\r\n", USERNAME);
    send(sockfd, command, strlen(command), 0);

    response[0] = '\0';
    retval = recv(sockfd, response, BUFFER_SIZE, 0);
    if (retval <= 0) {
        printf("Error: recv() failed\n");
        exit(1);
    }

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        FD_SET(fileno(stdin), &readfds);

        retval = select(sockfd + 1, &readfds, NULL, NULL, &timeout);
        if (retval == -1) {
            printf("Error: select() failed\n");
            exit(1);
        }

        if (FD_ISSET(sockfd, &readfds)) {
            response[0] = '\0';
            retval = recv(sockfd, response, BUFFER_SIZE, 0);
            if (retval <= 0) {
                printf("Error: recv() failed\n");
                exit(1);
            }

            printf("%s", response);
        }

        if (FD_ISSET(fileno(stdin), &readfds)) {
            fgets(command, BUFFER_SIZE, stdin);
            cptr = strchr(command, '\n');
            if (cptr!= NULL) {
                *cptr = '\0';
            }

            snprintf(buffer, BUFFER_SIZE, "%s\r\n", command);
            send(sockfd, buffer, strlen(buffer), 0);
        }
    }

    close(sockfd);
    return 0;
}