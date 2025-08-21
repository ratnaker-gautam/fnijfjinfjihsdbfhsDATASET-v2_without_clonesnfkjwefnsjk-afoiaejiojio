//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_START 1
#define PORT_END 65535

void *port_scan(void *arg);
void print_port_status(int port, const char *status);
void surreal_delay();

typedef struct {
    char *ip_address;
    int port;
} scan_data;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char *ip_address = argv[1];
    pthread_t threads[MAX_THREADS];
    scan_data scan_args[MAX_THREADS];
    int thread_count = 0;

    printf("In the land of binary dreams, we dance with ghosts of ports...\n");

    for (int port = PORT_START; port <= PORT_END; port++) {
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset thread count after joining
        }

        surreal_delay(); // A slight pause, in the orchestra of madness

        scan_args[thread_count].ip_address = ip_address;
        scan_args[thread_count].port = port;
        pthread_create(&threads[thread_count], NULL, port_scan, (void *)&scan_args[thread_count]);
        thread_count++;
    }

    // Join remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("As the curtain falls on our pixelated theater, the scanning is complete.\n");
    return EXIT_SUCCESS;
}

void *port_scan(void *arg) {
    scan_data *data = (scan_data *)arg;
    int sockfd;
    struct sockaddr_in server;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Chasing rainbows in socket creation...");
        return NULL; 
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(data->port);
    server.sin_addr.s_addr = inet_addr(data->ip_address);

    int connection_status = connect(sockfd, (struct sockaddr *)&server, sizeof(server));

    if (connection_status == 0) {
        print_port_status(data->port, "Open - a door to the unknown");
    } else {
        print_port_status(data->port, "Closed - a whisper in the void");
    }

    close(sockfd);
    return NULL;
}

void print_port_status(int port, const char *status) {
    printf("Port %d: %s\n", port, status);
}

void surreal_delay() {
    usleep((rand() % 100000) + 1); // Random delay to mimic the unpredictability of existence
}