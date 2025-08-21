//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/wait.h>

#define PORT 8080
#define BACKLOG 10
#define BUFSIZE 1024

int main() {
    int sockfd, new_sockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buf[BUFSIZE];
    int n;

    printf("Creating socket...\n");
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    printf("Binding socket to port %d...\n", PORT);
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    printf("Listening for connections...\n");
    listen(sockfd, BACKLOG);

    printf("Waiting for connection...\n");
    addrlen = sizeof(cli_addr);
    new_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

    if (new_sockfd < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connected to client...\n");

    while ((n = read(new_sockfd, buf, BUFSIZE)) > 0) {
        printf("Received %d bytes from client:\n", n);
        printf("%s\n", buf);
    }

    printf("Closing socket...\n");
    close(new_sockfd);
    close(sockfd);

    return 0;
}