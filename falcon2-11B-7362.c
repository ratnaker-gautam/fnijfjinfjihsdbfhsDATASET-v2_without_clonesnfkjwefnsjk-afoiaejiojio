//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

void error(const char *msg)
{
    perror(msg);
    exit(1);
}

int main(int argc, char **argv)
{
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <server>\n", argv[0]);
        exit(1);
    }

    char *host = argv[1];
    char buffer[1024];
    int sockfd, bytes_read, n, i;
    struct sockaddr_in server;
    struct timeval timeout;

    timeout.tv_sec = 2;
    timeout.tv_usec = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    bzero((char *) &server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    server.sin_addr.s_addr = inet_addr(host);

    if (connect(sockfd, (struct sockaddr *) &server, sizeof(server)) < 0) {
        error("ERROR connecting");
    }

    for (n = 0; n < 10; n++) {
        for (i = 0; i < 1024; i++) {
            send(sockfd, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", host, sizeof(host));
            buffer[0] = '\0';
            bytes_read = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
            if (bytes_read > 0) {
                printf("%s", buffer);
            } else {
                printf("Timeout\n");
            }
        }
    }

    close(sockfd);
    return 0;
}