//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE 65535

typedef struct {
    char *ip_address;
    int start_port;
    int end_port;
} ThreadData;

void *scan_port(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    char *ip_address = data->ip_address;
    int start_port = data->start_port;
    int end_port = data->end_port;

    for (int port = start_port; port <= end_port; port++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in target_addr;
        target_addr.sin_family = AF_INET;
        target_addr.sin_port = htons(port);
        inet_pton(AF_INET, ip_address, &target_addr.sin_addr);

        if (connect(sock, (struct sockaddr *)&target_addr, sizeof(target_addr)) == 0) {
            printf("Port %d is open\n", port);
        }
        close(sock);
    }
    pthread_exit(NULL);
}

void usage() {
    printf("Usage: port_scanner <IP_ADDRESS> <START_PORT> <END_PORT>\n");
}

int validate_ip(const char *ip) {
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ip, &(sa.sin_addr));
    return result != 0; 
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        usage();
        return EXIT_FAILURE;
    }

    char *ip_address = argv[1];
    int start_port = atoi(argv[2]);
    int end_port = atoi(argv[3]);

    if (!validate_ip(ip_address)) {
        fprintf(stderr, "Invalid IP address.\n");
        return EXIT_FAILURE;
    }

    if (start_port < 1 || end_port > PORT_RANGE || start_port > end_port) {
        fprintf(stderr, "Invalid port range. Please provide ports between 1 and %d.\n", PORT_RANGE);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_THREADS];
    int threads_count = 0;

    int total_ports = end_port - start_port + 1;
    int ports_per_thread = total_ports / MAX_THREADS;
    int remaining_ports = total_ports % MAX_THREADS;

    for (int i = 0; i < MAX_THREADS; i++) {
        if (threads_count >= total_ports) {
            break;
        }

        ThreadData *data = malloc(sizeof(ThreadData));
        data->ip_address = ip_address;
        data->start_port = start_port + (i * ports_per_thread);
        
        if (i == MAX_THREADS - 1) {
            data->end_port = end_port; // Last thread takes remaining ports
        } else {
            data->end_port = data->start_port + ports_per_thread - 1;
        }

        if (pthread_create(&threads[i], NULL, scan_port, (void *)data) != 0) {
            fprintf(stderr, "Failed to create thread %d\n", i);
            free(data);
            return EXIT_FAILURE;
        }
        threads_count += (data->end_port - data->start_port + 1);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        if (i < threads_count) {
            pthread_join(threads[i], NULL);
        }
    }

    printf("Port scanning completed.\n");
    return EXIT_SUCCESS;
}