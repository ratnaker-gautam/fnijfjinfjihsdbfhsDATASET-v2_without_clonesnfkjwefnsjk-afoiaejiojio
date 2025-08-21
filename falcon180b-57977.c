//Falcon-180B DATASET v1.0 Category: Networking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

int PORT = 8080;
int clients[10];
int num_clients = 0;
int sock = 0;
int max_clients = 10;

void *thread(void *arg) {
    int client_sock = *(int *) arg;
    char buffer[1024];
    while(1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_sock, buffer, sizeof(buffer), 0);
        if(bytes_received <= 0) {
            close(client_sock);
            return NULL;
        }
        send(client_sock, buffer, strlen(buffer), 0);
    }
}

void accept_connections() {
    while(1) {
        sock = accept(sock, (struct sockaddr *) NULL, NULL);
        if(sock < 0) {
            printf("Error accepting connection\n");
            continue;
        }
        if(num_clients >= max_clients) {
            send(sock, "Server is full\n", strlen("Server is full\n"), 0);
            close(sock);
            continue;
        }
        clients[num_clients] = sock;
        num_clients++;
        printf("New client connected\n");
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread, (void *) &clients[num_clients - 1]);
    }
}

int main() {
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0) {
        printf("Error creating socket\n");
        return 1;
    }
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if(bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        return 1;
    }
    if(listen(sock, 10) < 0) {
        printf("Error listening on socket\n");
        return 1;
    }
    printf("Server started on port %d\n", PORT);
    accept_connections();
    return 0;
}