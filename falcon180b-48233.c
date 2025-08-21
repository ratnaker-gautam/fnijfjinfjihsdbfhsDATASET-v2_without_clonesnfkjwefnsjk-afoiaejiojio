//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PORTS 65535
#define THREAD_NUM 10

// Function to create a new thread
void *thread_func(void *arg) {
    int port = *(int *)arg;
    char ip[16];
    int sock;
    struct sockaddr_in server;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(port);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        if (errno == ECONNREFUSED) {
            printf("Port %d is closed\n", port);
        } else {
            perror("connect");
        }
        close(sock);
        return NULL;
    }

    close(sock);
    printf("Port %d is open\n", port);
    return NULL;
}

int main() {
    int ports[MAX_PORTS];
    int i, j;

    // Initialize ports array
    for (i = 0; i < MAX_PORTS; i++) {
        ports[i] = i;
    }

    // Create threads
    pthread_t threads[THREAD_NUM];
    for (i = 0; i < THREAD_NUM; i++) {
        if (pthread_create(&threads[i], NULL, thread_func, (void *)&ports[i * MAX_PORTS / THREAD_NUM])!= 0) {
            printf("Error creating thread\n");
            exit(1);
        }
    }

    // Join threads
    for (i = 0; i < THREAD_NUM; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread\n");
            exit(1);
        }
    }

    return 0;
}