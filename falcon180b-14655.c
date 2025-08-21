//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

struct client_info {
    int sock;
    char username[50];
    char password[50];
    char hostname[50];
    char port[6];
};

void *handle_client(void *arg);

int main() {
    int listen_sock, new_sock;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);
    int max_clients = MAX_CLIENTS;
    int master_sock = socket(AF_INET, SOCK_STREAM, 0);

    setsockopt(master_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(110);

    bind(master_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(master_sock, max_clients);

    printf("POP3 Server is listening...\n");

    while (1) {
        new_sock = accept(master_sock, (struct sockaddr *)&client_addr, &addrlen);

        if (new_sock < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        if (max_clients == 0) {
            printf("Maximum number of clients reached\n");
            close(new_sock);
            continue;
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)&new_sock);
    }

    return 0;
}

void *handle_client(void *arg) {
    int sock = *(int *)arg;
    char buffer[BUFFER_SIZE];
    struct client_info client_info;

    memset(&client_info, 0, sizeof(client_info));

    recv(sock, client_info.username, 50, 0);
    recv(sock, client_info.password, 50, 0);
    recv(sock, client_info.hostname, 50, 0);
    recv(sock, client_info.port, 6, 0);

    printf("Client connected: %s:%s@%s:%s\n", client_info.username, client_info.password, client_info.hostname, client_info.port);

    close(sock);
}