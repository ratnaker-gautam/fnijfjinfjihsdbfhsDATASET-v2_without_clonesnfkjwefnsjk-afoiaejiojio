//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_PORT 65535
#define MIN_PORT 1
#define THREADS 10

typedef struct {
    int start_port;
    int end_port;
    char *ip_address;
} port_scan_data;

void *scan_ports(void *args) {
    port_scan_data *data = (port_scan_data *)args;
    struct sockaddr_in server;
    int sock;
    
    for (int port = data->start_port; port <= data->end_port; port++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Socket creation failed.");
            return NULL;
        }
        
        server.sin_family = AF_INET;
        server.sin_port = htons(port);
        server.sin_addr.s_addr = inet_addr(data->ip_address);
        
        // Set timeout for socket:
        struct timeval timeout;
        timeout.tv_sec = 1; 
        timeout.tv_usec = 0;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof timeout);
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof timeout);
        
        // Connection attempt:
        int connection_status = connect(sock, (struct sockaddr *)&server, sizeof(server));
        
        if (connection_status == 0) {
            printf("Port %d: Open\n", port);
        }
        
        close(sock);
    }
    
    return NULL;
}

void start_scan(const char* ip_address) {
    pthread_t threads[THREADS];
    port_scan_data data[THREADS];
    
    int ports_per_thread = (MAX_PORT - MIN_PORT + 1) / THREADS;
    for (int i = 0; i < THREADS; i++) {
        data[i].start_port = MIN_PORT + (i * ports_per_thread);
        data[i].end_port = (i == THREADS - 1) ? MAX_PORT : (data[i].start_port + ports_per_thread - 1);
        data[i].ip_address = (char *)ip_address;
        
        if (pthread_create(&threads[i], NULL, scan_ports, (void *)&data[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }
    
    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char *ip_address = argv[1];
    printf("Commencing port scan in this wasteland...\n");
    printf("Scanning IP: %s\n", ip_address);
    start_scan(ip_address);
    printf("The reconnaissance is complete. Knowledge is power.\n");
    
    return EXIT_SUCCESS;
}