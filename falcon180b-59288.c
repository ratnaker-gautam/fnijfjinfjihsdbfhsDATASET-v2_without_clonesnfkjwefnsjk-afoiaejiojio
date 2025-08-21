//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10
#define TRUE 1
#define FALSE 0
#define MAX_LINE 1000

int main(int argc, char *argv[]) {
    int master_socket, addrlen, new_socket, client_socket[30];
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    char buffer[MAX_LINE];

    if(argc < 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        exit(1);
    }

    if( (master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    if(setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if(bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))<0) {
        perror("bind failed");
        exit(1);
    }

    if(listen(master_socket, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    addrlen = sizeof(client_addr);

    while(TRUE) {
        if( (new_socket = accept(master_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        for(int i=0; i<30; i++) {
            if(client_socket[i] == 0) {
                client_socket[i] = new_socket;
                break;
            }
        }
    }

    return 0;
}