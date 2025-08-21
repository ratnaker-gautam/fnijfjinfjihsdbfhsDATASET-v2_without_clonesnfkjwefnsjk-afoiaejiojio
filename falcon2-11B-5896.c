//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset((char *)&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(struct sockaddr_in);
    portno = accept(sockfd, (struct sockaddr *)&serv_addr, &clilen);

    if (portno < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int n;

    while ((n = read(portno, buffer, BUFFER_SIZE)) > 0) {
        write(portno, buffer, n);
    }

    close(portno);

    return 0;
}