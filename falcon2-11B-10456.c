//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: active
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25

int main(int argc, char *argv[]) {
    int sockfd, numbytes, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char *host = "localhost";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, host, &serv_addr.sin_addr) <= 0) {
        perror("ERROR converting hostname to address");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Connected to localhost:%d\n", PORT);

    while (1) {
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        numbytes = write(sockfd, buffer, n);
        if (numbytes < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        printf("Sent: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}