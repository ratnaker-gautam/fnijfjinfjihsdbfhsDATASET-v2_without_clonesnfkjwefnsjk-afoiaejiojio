//Falcon-180B DATASET v1.0 Category: Firewall ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <errno.h>

#define BUF_SIZE 1024
#define IP_SIZE 16
#define PORT_SIZE 6
#define MAX_CONNECTIONS 10
#define FILTER_PORT 80
#define FILTER_IP "192.168.0.1"

struct connection {
    int sock;
    struct sockaddr_in addr;
};

void handle_connection(int sock, struct sockaddr_in addr) {
    char ip[IP_SIZE];
    inet_ntop(AF_INET, &addr.sin_addr, ip, IP_SIZE);
    printf("Connection from %s:%d\n", ip, ntohs(addr.sin_port));
    close(sock);
}

void filter_connections() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FILTER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(FILTER_IP);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_sock, MAX_CONNECTIONS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);

        if (client_sock == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if (client_addr.sin_port == htons(FILTER_PORT)) {
            handle_connection(client_sock, client_addr);
        } else {
            close(client_sock);
        }
    }
}

int main() {
    filter_connections();
    return 0;
}