//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <time.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define PING_COUNT 4
#define TIMEOUT 1

void log_qos_data(const char *message, float latency) {
    FILE *log_file = fopen("qos_log.txt", "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s: %.2f ms\n", ctime(&now), message, latency);
    fclose(log_file);
}

float ping_server(const char *host, int count) {
    struct sockaddr_in server_addr;
    struct timeval timeout;
    int sockfd;
    char buffer[BUFFER_SIZE];
    int sent_bytes, received_bytes;
    float avg_latency = 0;
    struct timespec start_time, end_time;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr(host);

    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    for (int i = 0; i < count; i++) {
        clock_gettime(CLOCK_REALTIME, &start_time);
        sent_bytes = sendto(sockfd, "ping", strlen("ping"), 0,
                            (struct sockaddr *)&server_addr, sizeof(server_addr));

        if (sent_bytes < 0) {
            perror("Send failed");
            continue;
        }

        received_bytes = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        clock_gettime(CLOCK_REALTIME, &end_time);

        if (received_bytes < 0) {
            log_qos_data("Ping failed", -1);
            continue;
        }

        float latency = (end_time.tv_sec - start_time.tv_sec) * 1000.0f + 
                        (end_time.tv_nsec - start_time.tv_nsec) / 1000000.0f;
        avg_latency += latency;

        log_qos_data("Ping response received", latency);
        printf("Ping %d: %.2f ms\n", i + 1, latency);
        sleep(1);
    }

    close(sockfd);
    return count > 0 ? avg_latency / count : -1;
}

void monitor_qos(const char *host) {
    while (1) {
        float average_latency = ping_server(host, PING_COUNT);
        if (average_latency < 0) {
            printf("Failed to retrieve average latency.\n");
        } else {
            printf("\nAverage Latency: %.2f ms\n", average_latency);
        }
        sleep(5); // Wait for 5 seconds before the next measurement
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *host = argv[1];
    printf("Starting QoS monitor for host: %s\n", host);
    monitor_qos(host);
    
    return EXIT_SUCCESS;
}