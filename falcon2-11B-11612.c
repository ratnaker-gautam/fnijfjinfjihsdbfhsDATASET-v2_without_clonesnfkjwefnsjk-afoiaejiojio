//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main() {
    int listen_sock, conn_sock, valread;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[BUF_SIZE];
    char *request = "GET / HTTP/1.1\r\n";

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(listen_sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding");
        exit(1);
    }

    if (listen(listen_sock, 10) < 0) {
        perror("Error listening");
        exit(1);
    }

    while (1) {
        conn_sock = accept(listen_sock, (struct sockaddr *) &cli_addr, &addrlen);
        if (conn_sock < 0) {
            perror("Error accepting");
            exit(1);
        }

        while ((valread = recv(conn_sock, buffer, BUF_SIZE, 0)) > 0) {
            if (strncmp(buffer, request, strlen(request)) == 0) {
                printf("Firewall bypassed! \n");
                if (write(conn_sock, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Access granted!</h1></body></html>", 95) < 0) {
                    perror("Error writing to client");
                    exit(1);
                }
                break;
            }
        }

        if (valread == 0) {
            printf("Connection closed by client\n");
            close(conn_sock);
            break;
        }

        if (valread < 0) {
            perror("Error reading from client");
            exit(1);
        }
    }

    close(listen_sock);
    return 0;
}