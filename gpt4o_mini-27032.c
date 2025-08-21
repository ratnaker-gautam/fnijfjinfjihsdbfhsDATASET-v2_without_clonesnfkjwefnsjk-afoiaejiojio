//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define IP_LOG_SIZE 256
#define EXIT_COMMAND "exit"
#define MAX_THREADS 5

// Struct for holding detected intrusion data
typedef struct {
    char ip_address[IP_LOG_SIZE];
    time_t timestamp;
} IntrusionLog;

// Circular buffer to hold detected intrusions
typedef struct {
    IntrusionLog logs[BUFFER_SIZE];
    int head;
    int tail;
    int count;
} CircularBuffer;

CircularBuffer buffer;

void initializeBuffer(CircularBuffer *buffer) {
    buffer->head = 0;
    buffer->tail = 0;
    buffer->count = 0;
}

// Function to add intrusion log to the circular buffer
void logIntrusion(CircularBuffer *buffer, const char *ip) {
    time_t now = time(NULL);
    snprintf(buffer->logs[buffer->head].ip_address, IP_LOG_SIZE, "%s", ip);
    buffer->logs[buffer->head].timestamp = now;

    if (buffer->count < BUFFER_SIZE) {
        buffer->count++;
    } else {
        // Overwrite the oldest log
        buffer->tail = (buffer->tail + 1) % BUFFER_SIZE;
    }
    buffer->head = (buffer->head + 1) % BUFFER_SIZE;
}

// Function to display intrusion logs
void displayLogs(const CircularBuffer *buffer) {
    printf("=== Intrusion Detection Logs ===\n");
    for (int i = 0; i < buffer->count; i++) {
        int index = (buffer->tail + i) % BUFFER_SIZE;
        printf("IP: %s | Timestamp: %s", buffer->logs[index].ip_address, ctime(&buffer->logs[index].timestamp));
    }
    printf("===============================\n");
}

// Function for monitoring incoming IPs (simulated)
void *monitorIPs(void *arg) {
    char *incomingIPs[] = {
        "192.168.1.10",
        "10.0.0.5",
        "172.16.0.15",
        "192.168.1.200",
        "10.0.0.75",
        NULL
    };

    int i = 0;
    while (1) {
        if (incomingIPs[i] != NULL) {
            // Log suspicious IP
            logIntrusion(&buffer, incomingIPs[i]);
            printf("Intrusion detected from IP: %s\n", incomingIPs[i]);
            displayLogs(&buffer);
            i++;
            sleep(2); // Simulate time between detections
        } else {
            // Loop back to the start of the simulation
            i = 0;
        }
    }
    return NULL;
}

// Function to simulate user command line interface
void *userInterface(void *arg) {
    char command[100];
    while (1) {
        printf("Enter command (type 'exit' to quit): ");
        fgets(command, 100, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, EXIT_COMMAND) == 0) {
            printf("Exiting the Intrusion Detection System...\n");
            exit(0);
        } else {
            printf("Unknown command: %s\n", command);
        }
    }
    return NULL;
}

int main() {
    pthread_t ip_monitor_thread, user_interface_thread;

    initializeBuffer(&buffer);
    
    // Create threads for monitoring IPs and user interface
    pthread_create(&ip_monitor_thread, NULL, monitorIPs, NULL);
    pthread_create(&user_interface_thread, NULL, userInterface, NULL);

    // Join threads (in this case, we won't reach this point as it's an infinite loop)
    pthread_join(ip_monitor_thread, NULL);
    pthread_join(user_interface_thread, NULL);

    return 0;
}