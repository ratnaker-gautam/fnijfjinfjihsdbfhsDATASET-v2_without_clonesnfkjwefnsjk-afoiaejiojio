//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE_MIN 1
#define PORT_RANGE_MAX 65535

struct hostent *gethostbyname(const char *name);

void *scan_ports(void *arg) {
    int sock = *(int *) arg;
    char ip[16];
    inet_ntop(AF_INET, &((struct sockaddr_in *) arg)->sin_addr, ip, sizeof(ip));

    for (int port = PORT_RANGE_MIN; port <= PORT_RANGE_MAX; port++) {
        if (connect(sock, (struct sockaddr *) arg, sizeof(struct sockaddr_in)) == 0) {
            printf("%s:%d - Open\n", ip, port);
            close(sock);
            return NULL;
        }
    }

    printf("%s - All ports closed\n", ip);
    close(sock);
    return NULL;
}

int main() {
    int num_threads = 5;
    pthread_t threads[MAX_THREADS];
    struct sockaddr_in server;
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) == -1) {
        printf("Error setting socket option\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT_RANGE_MIN);

    if (bind(sock, (struct sockaddr *) &server, sizeof(struct sockaddr_in)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(sock, MAX_THREADS) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Scanning %d threads\n", num_threads);

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, scan_ports, &server);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    close(sock);
    return 0;
}