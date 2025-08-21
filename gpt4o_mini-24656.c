//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_START 1
#define PORT_END 65535

int target_port;
char *target_ip;
pthread_mutex_t lock;

void *scan_port(void *arg) {
    int sock;
    struct sockaddr_in server;
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        fprintf(stderr, "Error creating socket.\n");
        return NULL;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(target_port);
    server.sin_addr.s_addr = inet_addr(target_ip);

    int connection_status = connect(sock, (struct sockaddr *)&server, sizeof(server));
    
    pthread_mutex_lock(&lock);
    if (connection_status == 0) {
        printf("Port %d is open!\n", target_port);
    } else {
        printf("Port %d is closed.\n", target_port);
    }
    pthread_mutex_unlock(&lock);
   
    close(sock);
    return NULL;
}

void scan_ports() {
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;
    
    for (target_port = PORT_START; target_port <= PORT_END; target_port++) {
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < MAX_THREADS; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0;
        }
        
        pthread_create(&threads[thread_count++], NULL, scan_port, NULL);
    }

    // Wait for remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    target_ip = argv[1];

    pthread_mutex_init(&lock, NULL);

    printf("Starting to scan ports on %s... Hold on tight!\n", target_ip);
    scan_ports();
    
    pthread_mutex_destroy(&lock);
    printf("Port scanning completed! Phew, what a ride!\n");
    
    return 0;
}