//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_THREADS 100
#define MAX_PORTS 65535

struct port_info {
    int port;
    char *service;
};

void *scan_thread(void *arg) {
    int sock = *(int *) arg;
    struct sockaddr_in target;
    int port = 0;

    while (port < MAX_PORTS) {
        target.sin_family = AF_INET;
        target.sin_port = htons(port);
        target.sin_addr.s_addr = inet_addr("127.0.0.1");

        if (connect(sock, (struct sockaddr *) &target, sizeof(target)) == 0) {
            char buffer[1024];
            int bytes_received = recv(sock, buffer, sizeof(buffer), 0);

            if (bytes_received > 0) {
                char *service = strstr(buffer, "\r\n");
                if (service!= NULL) {
                    service += 4;
                    while (*service!= '\r' && *service!= '\n') {
                        service++;
                    }
                    *service = '\0';
                    printf("Port %d: %s\n", port, service);
                }
            }
        }

        close(sock);
        port++;
    }

    return NULL;
}

int main() {
    int max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    int socks[MAX_THREADS];
    int i;

    for (i = 0; i < max_threads; i++) {
        if (pthread_create(&threads[i], NULL, scan_thread, &socks[i])!= 0) {
            printf("Error creating thread: %s\n", strerror(errno));
            exit(1);
        }
    }

    for (i = 0; i < max_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}