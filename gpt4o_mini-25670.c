//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024
#define MONITORING_INTERVAL 2

typedef struct {
    float latency;
    float jitter;
    float packet_loss;
} QoS_Metrics;

QoS_Metrics metrics = {0, 0, 0};
pthread_mutex_t lock;

void* monitor_qos(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        metrics.latency = (rand() % 100) / 10.0; // Simulated latency in ms
        metrics.jitter = (rand() % 50) / 10.0; // Simulated jitter in ms
        metrics.packet_loss = (rand() % 10); // Simulated packet loss in %
        pthread_mutex_unlock(&lock);
        sleep(MONITORING_INTERVAL);
    }
    return NULL;
}

void print_metrics() {
    while (1) {
        pthread_mutex_lock(&lock);
        printf("QoS Metrics:\n");
        printf("Latency: %.2f ms\n", metrics.latency);
        printf("Jitter: %.2f ms\n", metrics.jitter);
        printf("Packet Loss: %.2f%%\n", metrics.packet_loss);
        printf("--------------------------\n");
        pthread_mutex_unlock(&lock);
        sleep(MONITORING_INTERVAL);
    }
}

void network_test(const char* host, int port) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);
    
    snprintf(buffer, BUFFER_SIZE, "PING");
    sendto(sock, buffer, strlen(buffer), 0, (const struct sockaddr*)&server_addr, sizeof(server_addr));
    
    socklen_t len = sizeof(server_addr);
    recvfrom(sock, buffer, BUFFER_SIZE, 0, (struct sockaddr*)&server_addr, &len);
    printf("Received from server: %s\n", buffer);
    
    close(sock);
}

int main() {
    pthread_t qos_thread;

    if (pthread_mutex_init(&lock, NULL) != 0) {
        fprintf(stderr, "Mutex initialization failed\n");
        return 1;
    }

    pthread_create(&qos_thread, NULL, monitor_qos, NULL);
    
    // Start network test after QoS monitoring starts
    sleep(1);
    network_test("8.8.8.8", SERVER_PORT); // Google Public DNS for testing

    // Print metrics in main thread
    print_metrics();

    pthread_join(qos_thread, NULL);
    pthread_mutex_destroy(&lock);
    
    return 0;
}