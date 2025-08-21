//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define PING_INTERVAL 5
#define PING_TIMEOUT 3

typedef struct {
    int socket;
    struct sockaddr_in address;
    char *request;
    size_t request_size;
    char *response;
    size_t response_size;
} client_t;

void *handle_client(void *arg);

int main(int argc, char *argv[]) {
    int server_socket;
    struct sockaddr_in server_address;
    int opt = TRUE;
    int addrlen = sizeof(server_address);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (TRUE) {
        sleep(PING_INTERVAL);
        printf("Ping\n");
    }

    return 0;
}

void *handle_client(void *arg) {
    client_t *client = (client_t *)arg;
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 13\r\n\r\nHello, World!";

    send(client->socket, response, strlen(response), 0);

    close(client->socket);
    free(client->request);
    free(client->response);
    free(client);
}