//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: asynchronous
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 8080

void* client_thread(void* arg) {
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    connect(sock, (struct sockaddr*) &server_addr, sizeof(server_addr));
    char buffer[1024];
    while (true) {
        recv(sock, buffer, 1024, 0);
        printf("Client received: %s\n", buffer);
        send(sock, "Hello, server!", 13, 0);
    }
    return NULL;
}

void* server_thread(void* arg) {
    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    bind(sock, (struct sockaddr*) &client_addr, sizeof(client_addr));
    listen(sock, 3);
    int client_sock = accept(sock, NULL, NULL);
    char buffer[1024];
    while (true) {
        recv(client_sock, buffer, 1024, 0);
        printf("Server received: %s\n", buffer);
        send(client_sock, "Hello, client!", 13, 0);
    }
    return NULL;
}

int main() {
    pthread_t client_thread_id, server_thread_id;
    pthread_create(&client_thread_id, NULL, client_thread, NULL);
    pthread_create(&server_thread_id, NULL, server_thread, NULL);
    pthread_join(client_thread_id, NULL);
    pthread_join(server_thread_id, NULL);
    return 0;
}