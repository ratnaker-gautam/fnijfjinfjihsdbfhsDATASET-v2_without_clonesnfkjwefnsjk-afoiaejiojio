//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int sock;
struct sockaddr_in server;
pthread_t thread_id;

void *thread_function(void *arg) {
    char buffer[MAX];
    int bytes_received;
    while(1) {
        bytes_received = recv(sock, buffer, MAX, 0);
        if(bytes_received <= 0) {
            break;
        }
        printf("%s", buffer);
    }
    close(sock);
    pthread_exit(0);
}

int main() {
    int opt = 1;
    pthread_t thread_id;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    bind(sock, (SA *)&server, sizeof(server));

    listen(sock, 3);

    while(1) {
        printf("Waiting for connection...\n");
        accept(sock, (SA *)&server, sizeof(server));

        pthread_create(&thread_id, NULL, thread_function, NULL);
    }

    close(sock);
    return 0;
}