//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <errno.h>
#include <pthread.h>
#include <netdb.h>

// Define structures for network statistics
typedef struct {
    char interface[16];
    float latency; // in ms
    float jitter;  // in ms
    float packet_loss; // in percentage
} QoSData;

// Function Prototypes
void *monitor_qos(void *arg);
void ping(const char *ip, QoSData *qos);
void print_qos(QoSData *qos);

int main() {
    pthread_t qos_thread;
    QoSData qos_data;

    // Initialize QoSData
    strcpy(qos_data.interface, "eth0"); // Change to your network interface
    qos_data.latency = 0.0;
    qos_data.jitter = 0.0;
    qos_data.packet_loss = 0.0;

    // Create thread for QoS monitoring
    if (pthread_create(&qos_thread, NULL, monitor_qos, (void *)&qos_data) != 0) {
        perror("Failed to create QoS monitor thread");
        return 1;
    }

    // Main loop to keep the program running
    while (1) {
        sleep(10); // Monitor every 10 seconds
        print_qos(&qos_data);
    }

    // Join the thread (this line is never reached in this example)
    pthread_join(qos_thread, NULL);
    return 0;
}

void *monitor_qos(void *arg) {
    QoSData *qos = (QoSData *)arg;
    
    // Define the IP address to ping
    const char *target_ip = "8.8.8.8"; // Google's public DNS server for testing
    
    while (1) {
        ping(target_ip, qos);
        sleep(5); // Ping every 5 seconds
    }
    return NULL;
}

void ping(const char *ip, QoSData *qos) {
    char command[256];
    snprintf(command, sizeof(command), "ping -c 10 %s | tail -2", ip); // Ping and fetch last 2 lines

    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen failed");
        return;
    }

    char output[1024];
    if (fgets(output, sizeof(output), fp) != NULL) {
        sscanf(output, "rtt min/avg/max/mdev = %*f/%f/%*f/%f ms", &qos->latency, &qos->jitter);
    }

    // Get packet loss from the last line
    if (fgets(output, sizeof(output), fp) != NULL) {
        sscanf(output, "%*d packets transmitted, %*d received, %f%% packet loss", &qos->packet_loss);
    }

    pclose(fp);
}

void print_qos(QoSData *qos) {
    printf("Interface: %s\n", qos->interface);
    printf("Latency: %.2f ms\n", qos->latency);
    printf("Jitter: %.2f ms\n", qos->jitter);
    printf("Packet Loss: %.2f%%\n\n", qos->packet_loss);
}