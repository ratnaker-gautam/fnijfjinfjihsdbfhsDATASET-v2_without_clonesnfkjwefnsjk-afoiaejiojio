//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 5

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int opt = 1;
    int listen_sd, conn_sd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(cli_addr);
    
    listen_sd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (listen_sd == -1) {
        error_handling("socket failed");
    }
    
    if (setsockopt(listen_sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
    }
    
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    
    if (bind(listen_sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
    }
    
    if (listen(listen_sd, BACKLOG) < 0) {
        error_handling("listen");
    }
    
    while (1) {
        bzero(&cli_addr, sizeof(cli_addr));
        addrlen = sizeof(cli_addr);
        conn_sd = accept(listen_sd, (struct sockaddr *)&cli_addr, &addrlen);
        
        if (conn_sd < 0) {
            error_handling("accept");
        } else {
            char buffer[1024];
            bzero(buffer, sizeof(buffer));
            send(conn_sd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);
            
            while (recv(conn_sd, buffer, sizeof(buffer), 0) > 0) {
                printf("Received Data: %s", buffer);
                send(conn_sd, buffer, strlen(buffer), 0);
            }
            
            close(conn_sd);
        }
    }
    
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}