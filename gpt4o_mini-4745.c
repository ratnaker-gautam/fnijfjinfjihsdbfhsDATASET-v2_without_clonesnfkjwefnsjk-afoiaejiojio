//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NUM_SENSORS 3

typedef struct {
    int id;
    char data[BUFFER_SIZE];
} SensorData;

void* collect_data(void* arg);
void* analyze_data(void* arg);
void* send_alert(void* arg);
int detect_anomaly(SensorData* data);

SensorData sensors[NUM_SENSORS];

int main() {
    pthread_t collector_threads[NUM_SENSORS];
    pthread_t analyzer_thread, alert_thread;
    
    // Create sensor data collection threads
    for (int i = 0; i < NUM_SENSORS; ++i) {
        sensors[i].id = i + 1;
        pthread_create(&collector_threads[i], NULL, collect_data, (void*)&sensors[i]);
    }

    // Create analyzer and alert threads
    pthread_create(&analyzer_thread, NULL, analyze_data, NULL);
    pthread_create(&alert_thread, NULL, send_alert, NULL);

    // Join threads
    for (int i = 0; i < NUM_SENSORS; ++i) {
        pthread_join(collector_threads[i], NULL);
    }
    pthread_join(analyzer_thread, NULL);
    pthread_join(alert_thread, NULL);

    return 0;
}

void* collect_data(void* arg) {
    SensorData* sensor = (SensorData*)arg;
    int counter = 0;

    while (1) {
        sprintf(sensor->data, "Sensor %d data point: %d", sensor->id, counter++);
        printf("Sensor %d collected data: %s\n", sensor->id, sensor->data);
        sleep(1); // Simulate data collection interval
    }
}

void* analyze_data(void* arg) {
    while (1) {
        for (int i = 0; i < NUM_SENSORS; i++) {
            if (detect_anomaly(&sensors[i])) {
                printf("Anomaly detected in Sensor %d! Data: %s\n", sensors[i].id, sensors[i].data);
            }
        }
        sleep(2); // Simulate analysis interval
    }
}

void* send_alert(void* arg) {
    int sockfd;
    struct sockaddr_in server_addr;
    char alert_message[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Server address (local for simplicity)

    while (1) {
        sleep(5); // Wait before attempting to send alerts
        sprintf(alert_message, "ALERT: An anomaly has been detected in one of the sensors!");
        sendto(sockfd, alert_message, strlen(alert_message), MSG_CONFIRM, (const struct sockaddr*)&server_addr, sizeof(server_addr));
        printf("Alert sent: %s\n", alert_message);
    }
    close(sockfd);
}

int detect_anomaly(SensorData* data) {
    // Simple anomaly detection: trigger alert if data point is even (for demonstration)
    int value = atoi(strrchr(data->data, ':') + 2); // Extracting the value from data string
    return value % 2 == 0; // Detect anomaly based on arbitrary condition
}