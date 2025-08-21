//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "qos_monitor.log"
#define THRESHOLD_LATENCY 100      // in milliseconds
#define THRESHOLD_PACKET_LOSS 5    // in percentage
#define THRESHOLD_BANDWIDTH 1000    // in kbps
#define MONITOR_INTERVAL 5         // in seconds
#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    int latency;
    int packet_loss;
    int bandwidth;
} QoSData;

void logQoSData(QoSData data) {
    FILE *logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL) {
        perror("Unable to open log file");
        return;
    }
    
    fprintf(logFile, "Time: %s", ctime(&data.timestamp));
    fprintf(logFile, "Latency: %d ms\n", data.latency);
    fprintf(logFile, "Packet Loss: %d%%\n", data.packet_loss);
    fprintf(logFile, "Bandwidth: %d kbps\n\n", data.bandwidth);
    fclose(logFile);
}

QoSData generateRandomQoSData() {
    QoSData data;
    data.timestamp = time(NULL);
    data.latency = rand() % 200; // Simulating latency from 0 to 200 ms
    data.packet_loss = rand() % 10; // Simulating packet loss from 0% to 9%
    data.bandwidth = (rand() % 2000) + 500; // Simulating bandwidth from 500 kbps to 2500 kbps
    return data;
}

void evaluateQoS(QoSData data) {
    if (data.latency > THRESHOLD_LATENCY) {
        printf("Warning: High Latency Detected! - %d ms\n", data.latency);
    }
    if (data.packet_loss > THRESHOLD_PACKET_LOSS) {
        printf("Warning: High Packet Loss Detected! - %d%%\n", data.packet_loss);
    }
    if (data.bandwidth < THRESHOLD_BANDWIDTH) {
        printf("Warning: Low Bandwidth Detected! - %d kbps\n", data.bandwidth);
    }
}

void displayQoSStatistics(QoSData data[], int count) {
    printf("\n--- QoS Statistics Report ---\n");
    printf("Total Samples: %d\n", count);
    for (int i = 0; i < count; i++) {
        printf("Sample %d => Latency: %d ms | Packet Loss: %d%% | Bandwidth: %d kbps\n",
               i + 1, data[i].latency, data[i].packet_loss, data[i].bandwidth);
    }
    printf("\n-----------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    
    QoSData qosDataArray[MAX_LOG_ENTRIES];
    int sampleCount = 0;

    while (sampleCount < MAX_LOG_ENTRIES) {
        QoSData data = generateRandomQoSData();
        qosDataArray[sampleCount] = data;
        logQoSData(data);
        evaluateQoS(data);
        sampleCount++;
        
        sleep(MONITOR_INTERVAL); // Wait for the next interval
    }

    displayQoSStatistics(qosDataArray, sampleCount);
    return 0;
}