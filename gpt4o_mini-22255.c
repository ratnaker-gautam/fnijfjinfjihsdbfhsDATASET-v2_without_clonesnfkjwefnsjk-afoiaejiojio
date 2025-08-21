//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Structure to hold network statistics
typedef struct {
    char interface_name[32];
    float packet_loss;
    float latency; // in ms
    float jitter;  // in ms
} QoSStatistics;

// Function to simulate fetching network statistics
void fetch_network_statistics(QoSStatistics *stats) {
    // Simulate some statistics for demonstration
    strcpy(stats->interface_name, "eth0");
    stats->packet_loss = (rand() % 5) * 0.1; // Simulate packet loss between 0.0 to 0.4
    stats->latency = (rand() % 1000) * 0.1;  // Simulate latency from 0 to 100 ms
    stats->jitter = (rand() % 50);           // Simulate jitter from 0 to 50 ms
}

// Function to log QoS statistics to a file
void log_qos_statistics(QoSStatistics *stats, FILE *file) {
    fprintf(file, "Interface: %s\n", stats->interface_name);
    fprintf(file, "Packet Loss: %.2f%%\n", stats->packet_loss);
    fprintf(file, "Latency: %.2f ms\n", stats->latency);
    fprintf(file, "Jitter: %.2f ms\n", stats->jitter);
    fprintf(file, "Timestamp: %s", ctime(&(time_t){time(NULL)}));
    fprintf(file, "----------------------------------\n");
}

// Function to monitor and represent the QoS statistics
void monitor_qos() {
    QoSStatistics stats;
    FILE *file = fopen("qos_log.txt", "a");
    if (!file) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    int interval = 5; // Monitor every 5 seconds
    while (1) {
        fetch_network_statistics(&stats);
        log_qos_statistics(&stats, file);
        fflush(file);
        printf("Logged QoS stats for %s. Next update in %d seconds...\n", stats.interface_name, interval);
        sleep(interval);
    }
    
    fclose(file);
}

// Function to set up a simple server to communicate QoS data
void start_qos_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for connections on port %d...\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Send a welcome message
        char *welcome_message = "Welcome to the QoS monitor server!\n";
        send(new_socket, welcome_message, strlen(welcome_message), 0);

        // Read QoS statistics and return to the client
        QoSStatistics stats;
        fetch_network_statistics(&stats);

        // Create a message to send
        snprintf(buffer, BUFFER_SIZE,
                 "Interface: %s\nPacket Loss: %.2f%%\nLatency: %.2f ms\nJitter: %.2f ms\n",
                 stats.interface_name, stats.packet_loss, stats.latency, stats.jitter);

        send(new_socket, buffer, strlen(buffer), 0);
        close(new_socket);
    }
}

// Main function to initialize monitoring and server
int main() {
    srand(time(0)); // Initialize random seed

    // Fork process: One for monitoring and one for server
    if (fork() == 0) {
        monitor_qos();
    } else {
        start_qos_server();
    }

    return 0;
}