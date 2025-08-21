//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 50
#define PORT_START 1
#define PORT_END 65535

int ports[PORT_END - PORT_START + 1];
int num_ports;

void *scan_ports(void *arg) {
    int port = *(int *) arg;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int result = connect(sock, (struct sockaddr *) &addr, sizeof(addr));
    if (result == 0) {
        close(sock);
        printf("Port %d is open\n", port);
    } else {
        printf("Port %d is closed\n", port);
    }
    pthread_exit(0);
}

int main() {
    num_ports = 0;
    for (int i = PORT_START; i <= PORT_END; i++) {
        ports[num_ports++] = i;
    }

    pthread_t threads[MAX_THREADS];
    int rc;
    for (int i = 0; i < num_ports; i++) {
        rc = pthread_create(&threads[i], NULL, scan_ports, &ports[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < num_ports; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}