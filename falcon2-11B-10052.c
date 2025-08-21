//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>

#define PORT 8080

int main(int argc, char *argv[])
{
    int sockfd, len, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "ERROR, can't convert address\n");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        return 1;
    }

    printf("Connected to server.\n");

    while (1) {
        bzero(buffer, 1024);
        len = read(sockfd, buffer, 1024);
        if (len <= 0) {
            perror("ERROR reading from socket");
            return 1;
        }

        printf("%s", buffer);

        bzero(buffer, 1024);
        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("ERROR writing to socket");
            return 1;
        }

        printf("Sent: %s\n", buffer);
    }

    return 0;
}