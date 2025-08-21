//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFSIZE 256
#define PORT 80

int main(int argc, char *argv[]) {
    char buf[BUFSIZE];
    char addr[INET_ADDRSTRLEN];
    int sockfd, connfd, n;
    struct sockaddr_in serv_addr, cli_addr;

    if (argc!= 2) {
        printf("Usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        bzero(buf, BUFSIZE);
        n = read(sockfd, buf, BUFSIZE - 1);
        if (n <= 0) {
            perror("Error reading from socket");
            exit(1);
        }
        buf[n] = '\0';

        printf("%s", buf);

        // GPS Navigation Simulation code goes here

        printf("\n");
    }

    return 0;
}