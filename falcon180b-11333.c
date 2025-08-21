//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX 10

int sock;
int port = 8080;
int addrlen = sizeof(struct sockaddr_in);
char *ip = "127.0.0.1";

struct sockaddr_in serv_addr;

void *thread(void *ptr) {
    int *threadid = ptr;

    char buffer[1024];
    memset(buffer, 0, 1024);

    int bytes = sendto(sock, "PING", strlen("PING"), 0, (struct sockaddr *)&serv_addr, addrlen);

    if (bytes <= 0) {
        printf("Thread %d: Failed to sendto\n", *threadid);
        return NULL;
    }

    int bytes_recv = recvfrom(sock, buffer, 1024, 0, (struct sockaddr *)&serv_addr, &addrlen);

    if (bytes_recv <= 0) {
        printf("Thread %d: Failed to recvfrom\n", *threadid);
        return NULL;
    }

    printf("Thread %d: Received %d bytes\n", *threadid, bytes_recv);

    return NULL;
}

int main() {
    pthread_t thread_id[MAX];

    int i;

    printf("Creating threads...\n");

    for (i = 0; i < MAX; i++) {
        pthread_create(&thread_id[i], NULL, thread, (void *)&i);
    }

    for (i = 0; i < MAX; i++) {
        pthread_join(thread_id[i], NULL);
    }

    close(sock);

    return 0;
}