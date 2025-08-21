//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
#include <signal.h>

#define MAX_BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define MONITOR_INTERVAL 2 // seconds
#define LOG_FILE "qos_monitor_log.txt"

// Struct for QoS metrics
typedef struct {
    float latency;       // In milliseconds
    float jitter;        // In milliseconds
    float packetLoss;    // In percentage
} QoSMetrics;

// Global variable for keeping track of running state
volatile sig_atomic_t keepRunning = 1;

// Signal handler for clean exit
void intHandler(int dummy) {
    keepRunning = 0;
}

// Function to simulate latency testing
float simulateLatency() {
    // Simulating latency in ms
    return rand() % 100 + 1 + ((float)(rand() % 100) / 100);
}

// Function to simulate packet loss
float simulatePacketLoss() {
    return (rand() % 20) / 100.0; // 0 to 20% packet loss
}

// Function to log metrics to file
void logMetrics(QoSMetrics metrics) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "Latency: %.2f ms, Jitter: %.2f ms, Packet Loss: %.2f%%\n", 
                metrics.latency, metrics.jitter, metrics.packetLoss * 100);
        fclose(file);
    } else {
        printf("Failed to open log file.\n");
    }
}

// Function to monitor network QoS
void monitorQoS() {
    QoSMetrics metrics;
    while (keepRunning) {
        metrics.latency = simulateLatency();
        metrics.jitter = (rand() % 50) + 1; // Random jitter between 1ms and 50ms
        metrics.packetLoss = simulatePacketLoss();

        // Log the metrics
        logMetrics(metrics);

        // Display the metrics to console
        printf("Monitoring... Latency: %.2f ms, Jitter: %.2f ms, Packet Loss: %.2f%%\n", 
               metrics.latency, metrics.jitter, metrics.packetLoss * 100);

        // Sleep for defined interval
        sleep(MONITOR_INTERVAL);
    }
}

// Function to set up server for QoS testing
void setupServer() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(SERVER_PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen error");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", SERVER_PORT);
    while (keepRunning) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
            printf("Connection accepted. Send QoS data...\n");
            close(new_socket);
        }
    }
    close(server_fd);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Set up signal handling for clean exit
    signal(SIGINT, intHandler);

    // Start monitoring QoS
    if (fork() == 0) {
        monitorQoS();
        exit(0);
    } else {
        setupServer();
    }

    return 0;
}