//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

#define MAX_DEVICES 254
#define PING_TIMEOUT 1 // 1 second timeout for ping response

typedef struct {
    char ip[16];
    int is_alive;
} device_t;

device_t devices[MAX_DEVICES];
pthread_mutex_t lock;

void *ping_device(void *arg) {
    device_t *device = (device_t *)arg;
    struct sockaddr_in addr;
    int sockfd, result;

    addr.sin_family = AF_INET;
    addr.sin_port = 0;
    inet_pton(AF_INET, device->ip, &addr.sin_addr);
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return NULL;
    }
    
    // Set socket options for timeout
    struct timeval timeout;
    timeout.tv_sec = PING_TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    result = connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));
    close(sockfd);

    pthread_mutex_lock(&lock);
    device->is_alive = (result == 0) ? 1 : 0;
    pthread_mutex_unlock(&lock);

    return NULL;
}

void discover_devices() {
    pthread_t threads[MAX_DEVICES];
    
    for (int i = 1; i <= MAX_DEVICES; ++i) {
        snprintf(devices[i - 1].ip, sizeof(devices[i - 1].ip), "192.168.1.%d", i);
        devices[i - 1].is_alive = 0; // initially assume not alive

        if (pthread_create(&threads[i - 1], NULL, ping_device, &devices[i - 1]) != 0) {
            perror("Failed to create thread");
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_DEVICES; ++i) {
        pthread_join(threads[i], NULL);
    }
}

void print_results() {
    printf("Network Discovery Results:\n");
    for (int i = 0; i < MAX_DEVICES; ++i) {
        if (devices[i].is_alive) {
            printf("Device %s is online.\n", devices[i].ip);
        } else {
            printf("Device %s is offline.\n", devices[i].ip);
        }
    }
}

int main() {
    pthread_mutex_init(&lock, NULL);
    discover_devices();
    print_results();
    pthread_mutex_destroy(&lock);
    return 0;
}