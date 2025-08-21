//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_PORT 65535
#define THREADS 100

void *scan_port(void *arg);
void display_status(int port, const char *host, int status);

typedef struct {
    char *host;
    int port;
} port_scan_data;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *host = argv[1];
    pthread_t threads[THREADS];
    port_scan_data args[THREADS];
    int port_count = 0;

    printf("Starting port scan on %s...\n", host);

    for (int port = 1; port <= MAX_PORT; port++) {
        args[port_count].host = host;
        args[port_count].port = port;

        // Start a new thread for every 100 ports
        if (port_count < THREADS) {
            pthread_create(&threads[port_count], NULL, scan_port, (void *)&args[port_count]);
            port_count++;
        }
        if (port_count == THREADS || port == MAX_PORT) {
            for (int i = 0; i < port_count; i++) {
                pthread_join(threads[i], NULL);
            }
            port_count = 0; // Reset for next batch
        }
    }

    printf("Port scan completed for %s.\n", host);
    return EXIT_SUCCESS;
}

void *scan_port(void *arg) {
    port_scan_data *data = (port_scan_data *)arg;
    int sock;
    struct sockaddr_in server;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        return NULL;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(data->host);
    server.sin_port = htons(data->port);

    // Trying to connect to the port
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) >= 0) {
        display_status(data->port, data->host, 1); // Port is open
    } else {
        display_status(data->port, data->host, 0); // Port is closed
    }

    close(sock);
    return NULL;
}

void display_status(int port, const char *host, int status) {
    if (status) {
        printf("Port %d on %s is OPEN\n", port, host);
    } else {
        printf("Port %d on %s is CLOSED\n", port, host);
    }
}