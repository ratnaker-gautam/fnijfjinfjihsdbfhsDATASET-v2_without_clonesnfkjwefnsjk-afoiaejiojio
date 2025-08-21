//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 100

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[MAX];
    int addrlen = sizeof(cli_addr);
    int con = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
        error("Socket failed");

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt,
              sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("Bind failed");

    if (listen(sockfd, 5) < 0)
        error("Listen failed");

    while (1) {
        printf("Waiting for connections...\n");
        con = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
        if (con < 0)
            error("Accept failed");
        printf("Connection accepted\n");
        send(con, "SERVER: Welcome to the chat server\n", strlen("SERVER: Welcome to the chat server\n"), 0);
        while (1) {
            bzero(buffer, MAX);
            int len = recv(con, buffer, MAX, 0);
            if (len <= 0) {
                close(con);
                break;
            }
            printf("Received message: %s", buffer);
            send(con, buffer, strlen(buffer), 0);
        }
    }
    return 0;
}