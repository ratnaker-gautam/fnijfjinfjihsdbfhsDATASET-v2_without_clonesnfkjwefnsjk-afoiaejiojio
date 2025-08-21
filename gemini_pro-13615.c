//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#pragma pack(1)
struct msg {
    char type;
    char data[1024];
};

int main() {
    int sockfd, newsockfd, portno, clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("could not create the socket");
        exit(1);
    }
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    int n = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (n < 0) {
        perror("could not bind the socket");
        exit(1);
    }
    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    for (;;) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t *)&clilen);
        if (newsockfd < 0) {
            perror("could not accept the connection");
            exit(1);
        }
        char name[256];
        read(newsockfd, name, 256);
        printf("New connection from %s\n", name);
        struct msg msg;
        for (;;) {
            read(newsockfd, &msg, sizeof(msg));
            if (msg.type == 'q') {
                break;
            }
            char recv[1024];
            sprintf(recv, "%s: %s", name, msg.data);
            for (int i = 0; i < 1024; i++) {
                if (recv[i] == '\n') {
                    recv[i] = '\0';
                    break;
                }
            }
            printf("%s\n", recv);
            int n = write(newsockfd, recv, strlen(recv));
            if (n < 0) {
                perror("could not write to the socket");
                exit(1);
            }
        }
        close(newsockfd);
    }
    close(sockfd);
    return 0;
}