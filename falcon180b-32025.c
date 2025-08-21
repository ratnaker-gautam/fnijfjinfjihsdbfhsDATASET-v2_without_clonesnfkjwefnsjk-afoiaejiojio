//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define SERVER "speedtest.net"
#define PORT 8080
#define PACKET_SIZE 1024
#define NUM_THREADS 5
#define SLEEP_TIME 100000
#define MAX_CONNECTIONS 100

int num_connections = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *arg) {
    int sock = *((int *) arg);
    char buffer[PACKET_SIZE];
    int bytes_received;

    while (1) {
        pthread_mutex_lock(&lock);
        if (num_connections >= MAX_CONNECTIONS) {
            printf("Maximum connections reached. Exiting thread.\n");
            pthread_mutex_unlock(&lock);
            break;
        }
        num_connections++;
        pthread_mutex_unlock(&lock);

        bytes_received = recv(sock, buffer, PACKET_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Connection closed.\n");
            break;
        }
    }

    close(sock);
    pthread_exit(0);
}

int main() {
    int sock, new_sock, addrlen;
    struct sockaddr_in server_addr, client_addr;
    pthread_t threads[MAX_CONNECTIONS];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket.\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server.\n");
        return 1;
    }

    addrlen = sizeof(client_addr);

    while (1) {
        new_sock = accept(sock, (struct sockaddr *) &client_addr, &addrlen);
        if (new_sock < 0) {
            printf("Error accepting connection.\n");
            continue;
        }

        pthread_create(&threads[num_connections], NULL, thread_func, (void *) &new_sock);
        num_connections++;
    }

    for (int i = 0; i < num_connections; i++) {
        pthread_join(threads[i], NULL);
    }

    close(sock);
    return 0;
}