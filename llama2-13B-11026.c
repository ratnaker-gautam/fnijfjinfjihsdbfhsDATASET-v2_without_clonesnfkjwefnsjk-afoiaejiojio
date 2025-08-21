//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

struct server_context {
    int sock;
    struct sockaddr_in server_addr;
    socklen_t server_addr_len;
};

struct client_context {
    int sock;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
};

void* server_thread(void* arg) {
    struct server_context* ctx = arg;
    listen(ctx->sock, 3);
    socklen_t client_addr_len = sizeof(struct sockaddr_in);
    int client_sock = accept(ctx->sock, (struct sockaddr*) &ctx->server_addr, &client_addr_len);
    char buffer[BUFFER_SIZE];
    read(client_sock, buffer, BUFFER_SIZE);
    printf("Received message from client: %s\n", buffer);
    close(client_sock);
    pthread_exit(NULL);
}

void* client_thread(void* arg) {
    struct client_context* ctx = arg;
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    socklen_t server_addr_len = sizeof(struct sockaddr_in);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    connect(sock, (struct sockaddr*) &server_addr, server_addr_len);
    char buffer[BUFFER_SIZE];
    write(sock, "Hello, client!", 13);
    read(sock, buffer, BUFFER_SIZE);
    printf("Received message from server: %s\n", buffer);
    close(sock);
    pthread_exit(NULL);
}

int main() {
    int sock_server = socket(AF_INET, SOCK_STREAM, 0);
    struct server_context server_ctx = {
        .sock = sock_server,
        .server_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(8080),
            .sin_addr.s_addr = inet_addr("127.0.0.1")
        },
        .server_addr_len = sizeof(struct sockaddr_in)
    };
    pthread_t server_thread_id;
    pthread_create(&server_thread_id, NULL, server_thread, &server_ctx);

    int sock_client = socket(AF_INET, SOCK_STREAM, 0);
    struct client_context client_ctx = {
        .sock = sock_client,
        .client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(8080),
            .sin_addr.s_addr = inet_addr("127.0.0.1")
        },
        .client_addr_len = sizeof(struct sockaddr_in)
    };
    pthread_t client_thread_id;
    pthread_create(&client_thread_id, NULL, client_thread, &client_ctx);

    pthread_join(server_thread_id, NULL);
    pthread_join(client_thread_id, NULL);
    close(sock_server);
    close(sock_client);
    return 0;
}