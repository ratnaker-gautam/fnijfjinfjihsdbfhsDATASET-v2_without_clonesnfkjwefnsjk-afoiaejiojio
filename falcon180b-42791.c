//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_PORTS 65535
#define THREADS_COUNT 100
#define BUFFER_SIZE 1024

int ports[MAX_PORTS];
int count = 0;

void *thread_function(void *arg) {
    int thread_id = *(int *) arg;
    int start_port = thread_id * (MAX_PORTS / THREADS_COUNT) + 1;
    int end_port = (thread_id == THREADS_COUNT - 1)? MAX_PORTS : start_port + (MAX_PORTS / THREADS_COUNT) - 1;

    for (int i = start_port; i <= end_port; i++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock == -1) {
            continue;
        }

        struct sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_port = htons(i);
        addr.sin_addr.s_addr = INADDR_ANY;

        if (connect(sock, (struct sockaddr *) &addr, sizeof(addr)) == 0) {
            close(sock);
            ports[count++] = i;
        } else {
            close(sock);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[THREADS_COUNT];

    for (int i = 0; i < THREADS_COUNT; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    for (int i = 0; i < THREADS_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Open ports:\n");
    for (int i = 0; i < count; i++) {
        printf("%d\n", ports[i]);
    }

    return 0;
}