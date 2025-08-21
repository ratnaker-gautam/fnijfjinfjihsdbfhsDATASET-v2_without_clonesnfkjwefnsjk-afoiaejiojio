//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char **argv) {

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s hostname\n", argv[0]);
        exit(1);
    }

    int server_fd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(serv_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket error");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind error");
        exit(1);
    }

    listen(server_fd, 5);

    newsockfd = accept(server_fd, (struct sockaddr *)&cli_addr, &addrlen);
    if (newsockfd < 0) {
        perror("accept error");
        exit(1);
    }

    printf("Connection from %s:%d established\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    int recv_size;
    char buf[1024];

    while (1) {
        recv_size = recv(newsockfd, buf, sizeof(buf), 0);
        if (recv_size < 0) {
            perror("recv error");
            exit(1);
        }

        printf("Received from client: %s\n", buf);
        if (strcmp(buf, "exit") == 0) {
            break;
        }
        send(newsockfd, buf, sizeof(buf), 0);
    }

    close(newsockfd);
    close(server_fd);

    return 0;
}