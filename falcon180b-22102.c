//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>
#include <time.h>

#define BUF_SIZE 1024
#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
    int sd, new_sd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);
    char buffer[BUF_SIZE];
    
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }
    
    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }
    
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    
    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }
    
    if (listen(sd, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }
    
    while (1) {
        new_sd = accept(sd, (struct sockaddr *)&cli_addr, &addrlen);
        if (new_sd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }
        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        
        while (1) {
            memset(buffer, 0, BUF_SIZE);
            int bytes_received = recv(new_sd, buffer, BUF_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                close(new_sd);
                break;
            }
            printf("Received %d bytes: %s\n", bytes_received, buffer);
            send(new_sd, buffer, bytes_received, 0);
        }
    }
    
    close(sd);
    return 0;
}