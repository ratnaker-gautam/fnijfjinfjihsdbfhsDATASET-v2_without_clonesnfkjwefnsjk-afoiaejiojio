//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PORTS 65535

struct port_info {
    int port;
    char *service_name;
    int is_open;
};

void *scan_port(void *arg) {
    struct port_info *port_info = (struct port_info *)arg;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_info->port);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
        port_info->is_open = 1;
        close(sock);
    } else {
        port_info->is_open = 0;
        close(sock);
    }

    return NULL;
}

int main() {
    int max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    struct port_info ports[MAX_PORTS];

    for (int i = 1; i <= MAX_PORTS; i++) {
        ports[i - 1].port = i;
        ports[i - 1].service_name = NULL;
        ports[i - 1].is_open = 0;
    }

    for (int i = 1; i <= MAX_THREADS; i++) {
        pthread_create(&threads[i - 1], NULL, scan_port, &ports[i - 1]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 1; i <= MAX_PORTS; i++) {
        if (ports[i - 1].is_open) {
            printf("%d - %s\n", i, ports[i - 1].service_name);
        }
    }

    return 0;
}