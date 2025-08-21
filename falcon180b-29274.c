//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PORTS 65535
#define THREAD_COUNT 10

int ports[MAX_PORTS];
int port_count = 0;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start_port = thread_id * (MAX_PORTS / THREAD_COUNT);
    int end_port = (thread_id + 1) * (MAX_PORTS / THREAD_COUNT);

    for (int i = start_port; i < end_port; i++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in serv_addr;
        memset(&serv_addr, 0, sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(i);
        serv_addr.sin_addr.s_addr = INADDR_ANY;

        if (connect(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == 0) {
            close(sock);
            ports[port_count++] = i;
        }
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[THREAD_COUNT];

    for (i = 0; i < MAX_PORTS; i++) {
        ports[i] = -1;
    }

    printf("Enter the IP address: ");
    char ip[16];
    scanf("%s", ip);

    printf("Enter the starting port: ");
    int start_port;
    scanf("%d", &start_port);

    printf("Enter the ending port: ");
    int end_port;
    scanf("%d", &end_port);

    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Open ports:\n");
    for (i = 0; i < port_count; i++) {
        printf("%d\n", ports[i]);
    }

    return 0;
}