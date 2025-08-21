//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

#define MAX_PORTS 65535
#define MAX_THREADS 100

int ports[MAX_PORTS];
int num_ports;

void *thread_func(void *arg) {
    int port = *(int *) arg;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket: %s\n", strerror(errno));
        return NULL;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == 0) {
        printf("Port %d is open\n", port);
        close(sock);
    } else {
        printf("Port %d is closed\n", port);
        close(sock);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    struct in_addr ip;
    if (inet_pton(AF_INET, argv[1], &ip)!= 1) {
        printf("Invalid IP address\n");
        return 1;
    }

    num_ports = 0;
    for (int i = 1; i <= MAX_PORTS; i++) {
        if (i == 22 || i == 80 || i == 443) { // skip common ports
            continue;
        }
        ports[num_ports++] = i;
    }

    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < num_ports; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ports[i]);
    }

    for (int i = 0; i < num_ports; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}