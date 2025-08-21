//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 80

typedef struct {
    int sockfd;
    struct sockaddr_in serv_addr;
} serv_info;

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int opt = TRUE, sd, newsd, addrlen = sizeof(serv_info);
    char buffer[MAX_LINE];
    serv_info serv;

    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        exit(0);
    }

    memset(&serv, 0, sizeof(serv_info));

    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error_handling("socket failed");
    }

    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
    }

    serv.serv_addr.sin_family = AF_INET;
    serv.serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv.serv_addr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&serv.serv_addr, sizeof(serv.serv_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(sd, BACKLOG) < 0) {
        error_handling("listen");
    }

    while (TRUE) {
        if ((newsd = accept(sd, (struct sockaddr *)&serv.serv_addr, (socklen_t*) &addrlen)) < 0) {
            error_handling("accept");
        }

        printf("New connection from %s:%d\n", inet_ntoa(serv.serv_addr.sin_addr), ntohs(serv.serv_addr.sin_port));

        send(newsd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        close(newsd);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}