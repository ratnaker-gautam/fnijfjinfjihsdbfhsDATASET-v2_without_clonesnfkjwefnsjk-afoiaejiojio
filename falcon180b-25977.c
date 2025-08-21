//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 100
#define MAX_PORTS 65535

int ports[MAX_PORTS];
int num_ports = 0;

void *scan_port(void *arg) {
    int port = *(int *) arg;
    int sock = socket(PF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        perror("socket");
        return NULL;
    }

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        close(sock);
        printf("Port %d is open\n", port);
    } else {
        close(sock);
        printf("Port %d is closed\n", port);
    }

    return NULL;
}

int main() {
    int i, j;
    for (i = 1; i <= MAX_PORTS; i++) {
        ports[num_ports++] = i;
    }

    pthread_t threads[MAX_THREADS];
    for (i = 0; i < MAX_THREADS; i++) {
        for (j = 0; j < num_ports; j++) {
            pthread_create(&threads[i], NULL, scan_port, &ports[j]);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}