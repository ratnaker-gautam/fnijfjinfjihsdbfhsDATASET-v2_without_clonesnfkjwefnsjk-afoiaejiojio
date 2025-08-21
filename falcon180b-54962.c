//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 100
#define MAX_PORTS 65535
#define PORT_RANGE "1-65535"

int ports[MAX_PORTS];
int num_ports = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *scan_ports(void *arg) {
    int thread_id = (int) arg;
    int start_port = thread_id * (MAX_PORTS / MAX_THREADS) + 1;
    int end_port = (thread_id == MAX_THREADS - 1)? MAX_PORTS : start_port + (MAX_PORTS / MAX_THREADS) - 1;

    for (int i = start_port; i <= end_port; i++) {
        pthread_mutex_lock(&mutex);
        if (num_ports >= MAX_PORTS) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        ports[num_ports++] = i;
        pthread_mutex_unlock(&mutex);

        int sock = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server;
        memset(&server, 0, sizeof(server));
        server.sin_family = AF_INET;
        server.sin_port = htons(i);
        inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

        int result = connect(sock, (struct sockaddr *)&server, sizeof(server));
        if (result == 0) {
            printf("%d: Open\n", i);
        } else {
            printf("%d: Closed\n", i);
        }
        close(sock);
    }

    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, scan_ports, (void *)i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Scanning complete.\n");
    return 0;
}