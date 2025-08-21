//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define BUF_SIZE 1024

typedef struct {
    int sock;
    struct sockaddr_in server_addr;
} tcp_client;

void error_handling(char* message) {
    perror(message);
    exit(1);
}

int create_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket failed");
    }
    return sock;
}

int connect_to_server(tcp_client* client, char* ip_addr, int port) {
    client->server_addr.sin_family = AF_INET;
    client->server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip_addr, &client->server_addr.sin_addr);

    if (connect(client->sock, (struct sockaddr*)&client->server_addr, sizeof(client->server_addr)) == -1) {
        error_handling("connect failed");
    }
    return TRUE;
}

int send_data(tcp_client* client, char* data, int len) {
    if (send(client->sock, data, len, 0) == -1) {
        error_handling("send failed");
    }
    return TRUE;
}

int recv_data(tcp_client* client, char* data, int len) {
    if (recv(client->sock, data, len, 0) == -1) {
        error_handling("recv failed");
    }
    return TRUE;
}

int close_socket(tcp_client* client) {
    if (close(client->sock) == -1) {
        error_handling("close failed");
    }
    return TRUE;
}

int main() {
    char ip_addr[16] = "127.0.0.1";
    int port = 8080;
    tcp_client client;

    client.sock = create_socket(port);
    connect_to_server(&client, ip_addr, port);

    char buffer[BUF_SIZE];
    while (1) {
        bzero(buffer, BUF_SIZE);
        if (recv_data(&client, buffer, BUF_SIZE) == FALSE) {
            break;
        }
        printf("Received data: %s\n", buffer);
    }

    close_socket(&client);
    return 0;
}