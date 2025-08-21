//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sockfd;
    struct addrinfo serverinfo;
    struct addrinfo hints;
    int retval;
    char sendbuf[1024];
    char recvbuf[1024];

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    retval = getaddrinfo("localhost", "8080", &hints, &serverinfo);

    if (retval!= 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(retval));
        exit(1);
    }

    sockfd = socket(serverinfo.ai_family, serverinfo.ai_socktype, serverinfo.ai_protocol);

    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    printf("Connecting to server...\n");
    retval = connect(sockfd, serverinfo.ai_addr, serverinfo.ai_addrlen);

    if (retval == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to server!\n");

    while (1) {
        printf("Enter a message: ");
        fgets(sendbuf, sizeof(sendbuf), stdin);
        send(sockfd, sendbuf, strlen(sendbuf), 0);

        memset(recvbuf, 0, sizeof(recvbuf));
        retval = recv(sockfd, recvbuf, sizeof(recvbuf), 0);

        if (retval == 0) {
            printf("Server disconnected\n");
            break;
        }

        printf("Received message: %s\n", recvbuf);
    }

    close(sockfd);
    return 0;
}