//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <errno.h>

#define MAX_SIZE 1024
#define SERVER_PORT 8080

typedef struct {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_SIZE];
    int buffer_size;
} client_t;

int create_socket(client_t *client) {
    client->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client->sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int connect_to_server(client_t *client) {
    memset(&client->server_addr, 0, sizeof(client->server_addr));
    client->server_addr.sin_family = AF_INET;
    client->server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    client->server_addr.sin_port = htons(SERVER_PORT);

    if (connect(client->sock, (struct sockaddr *)&client->server_addr, sizeof(client->server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int send_request(client_t *client, char *request) {
    int len = strlen(request);
    if (send(client->sock, request, len, 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int receive_response(client_t *client) {
    memset(client->buffer, 0, MAX_SIZE);
    client->buffer_size = recv(client->sock, client->buffer, MAX_SIZE, 0);
    if (client->buffer_size == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int main() {
    int i;
    client_t client;

    for (i = 0; i < 10; i++) {
        create_socket(&client);
        connect_to_server(&client);
        send_request(&client, "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n");
        receive_response(&client);
        close(client.sock);
    }

    return 0;
}