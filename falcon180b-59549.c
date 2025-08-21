//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_LINE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_fd == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if(bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if(listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen");
    }

    while(1) {
        socklen_t addr_size = sizeof(client_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);

        if(client_fd < 0) {
            error_handling("accept");
        }

        printf("New client connected with IP: %s and port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while(1) {
            bzero(buffer, MAX_LINE);
            if(recv(client_fd, buffer, MAX_LINE, 0) <= 0) {
                break;
            }

            printf("Received message: %s\n", buffer);

            if(send(client_fd, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                error_handling("send");
            }
        }

        close(client_fd);
    }

    return 0;
}