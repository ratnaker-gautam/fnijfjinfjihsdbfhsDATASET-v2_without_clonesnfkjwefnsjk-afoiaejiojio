//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_LINE 1024
#define MAX_HOST 256
#define MAX_USER 64
#define MAX_PASS 64

int main(int argc, char **argv) {
    int sockfd, portno;
    struct hostent *server;
    char buffer[MAX_LINE];
    char *host = "localhost";
    char *user = "ada";
    char *pass = "lovelace";

    if (argc >= 2) {
        host = argv[1];
    }

    if (argc >= 4) {
        user = argv[2];
        pass = argv[3];
    }

    server = gethostbyname(host);

    if (server == NULL) {
        printf("Error: could not resolve host %s\n", host);
        exit(1);
    }

    portno = 110;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error: could not create socket\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) server, sizeof(struct sockaddr)) < 0) {
        printf("Error: could not connect to %s\n", host);
        exit(1);
    }

    printf("Connected to %s\n", host);

    while (1) {
        bzero(buffer, MAX_LINE);
        fgets(buffer, MAX_LINE, stdin);

        if (strncasecmp(buffer, "quit", 4) == 0) {
            break;
        }

        send(sockfd, buffer, strlen(buffer), 0);

        bzero(buffer, MAX_LINE);
        if (recv(sockfd, buffer, MAX_LINE, 0) <= 0) {
            printf("Error: could not receive data from server\n");
            exit(1);
        }

        printf("%s", buffer);
    }

    close(sockfd);
    exit(0);
}