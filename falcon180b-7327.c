//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define TRUE    1
#define FALSE   0
#define PORT    7
#define SA struct sockaddr

int main(int argc, char *argv[]) {
    int sockfd, retval, err;
    struct hostent *he;
    struct sockaddr_in server;
    char *hostname;
    char *message;

    if (argc!= 2) {
        printf("Usage:./ping <hostname>\n");
        return 1;
    }

    hostname = argv[1];
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error: socket failed\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sockfd, (SA *)&server, sizeof(server)) == -1) {
        printf("Error: connect failed\n");
        close(sockfd);
        return 1;
    }

    printf("Connection established with %s\n", hostname);

    while (TRUE) {
        message = "I love you";
        retval = send(sockfd, message, strlen(message), 0);

        if (retval == -1) {
            printf("Error: send failed\n");
            close(sockfd);
            return 1;
        }

        printf("Sent %d bytes of data\n", retval);

        memset(message, 0, strlen(message));
        retval = recv(sockfd, message, sizeof(message), 0);

        if (retval == -1) {
            printf("Error: recv failed\n");
            close(sockfd);
            return 1;
        }

        printf("Received %d bytes of data\n", retval);

        if (strcmp(message, "I love you too") == 0) {
            printf("Connection closed by %s\n", hostname);
            break;
        }
    }

    close(sockfd);
    return 0;
}