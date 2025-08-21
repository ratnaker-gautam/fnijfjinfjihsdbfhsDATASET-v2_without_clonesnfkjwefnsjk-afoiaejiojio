//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888
#define BACKLOG 10
#define MAX_CLIENT_NUM 10

int server_socket, new_socket, addrlen;
struct sockaddr_in server_addr, client_addr;
pthread_t thread_id[MAX_CLIENT_NUM];
int client_socket[MAX_CLIENT_NUM];
int thread_count = 0;

void *thread_func(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            printf("Client %d disconnected\n", client_socket);
            close(client_socket);
            pthread_exit(NULL);
        }
        printf("Message from client %d: %s\n", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }
}

int main() {
    int opt = TRUE;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
    while (thread_count < MAX_CLIENT_NUM) {
        addrlen = sizeof(client_addr);
        new_socket = accept(server_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);
        if (new_socket == -1) {
            printf("Error on accept\n");
        } else {
            printf("New client connected, socket fd is %d\n", new_socket);
            pthread_create(&thread_id[thread_count], NULL, thread_func, (void*)&new_socket);
            thread_count++;
        }
    }
    while (TRUE) {
        sleep(1);
    }
    return 0;
}