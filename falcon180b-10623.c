//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXDATASIZE 1024
#define SERVERPORT 8080

int main(int argc, char *argv[]) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char buffer[MAXDATASIZE];
    int addrlen;
    int opt = 1;

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(proxy_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(8080);

    bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr));
    listen(proxy_socket, 5);

    while(1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &addrlen);

        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        server_addr.sin_port = htons(SERVERPORT);

        connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

        while(1) {
            memset(buffer, 0, MAXDATASIZE);
            int bytes_received = recv(client_socket, buffer, MAXDATASIZE, 0);

            if (bytes_received <= 0) {
                close(client_socket);
                close(server_socket);
                break;
            }

            send(server_socket, buffer, bytes_received, 0);

            int bytes_sent = recv(server_socket, buffer, MAXDATASIZE, 0);

            if (bytes_sent <= 0) {
                close(client_socket);
                close(server_socket);
                break;
            }

            send(client_socket, buffer, bytes_sent, 0);
        }
    }

    return 0;
}