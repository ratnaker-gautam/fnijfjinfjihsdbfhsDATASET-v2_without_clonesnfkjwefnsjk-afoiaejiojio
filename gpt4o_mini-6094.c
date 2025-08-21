//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <time.h>
#include <errno.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define PACKET_SIZE 1024
#define TEST_DURATION 10 // seconds

typedef struct {
    int client_id;
    double latency;
    int socket;
} ClientData;

void *client_function(void *arg) {
    ClientData *data = (ClientData *) arg;
    struct sockaddr_in server_addr;
    char packet[PACKET_SIZE];
    int packets_sent = 0, packets_lost = 0, total_latency = 0;

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Create socket
    data->socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (data->socket < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    time_t start_time = time(NULL);
    while (time(NULL) - start_time < TEST_DURATION) {
        clock_t send_time = clock();
        snprintf(packet, sizeof(packet), "Ping from client %d", data->client_id);
        
        if (sendto(data->socket, packet, strlen(packet), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Send failed");
            continue;
        }
        packets_sent++;

        // Wait for reply (non-blocking)
        struct sockaddr_in from_addr;
        socklen_t from_len = sizeof(from_addr);
        char response[PACKET_SIZE];
        int response_len = recvfrom(data->socket, response, sizeof(response), MSG_DONTWAIT, (struct sockaddr *)&from_addr, &from_len);

        if (response_len < 0 && errno != EAGAIN) {
            perror("Receive failed");
            packets_lost++;
            continue;
        }
        
        if (response_len >= 0) {
            clock_t receive_time = clock();
            double current_latency = (double)(receive_time - send_time) / CLOCKS_PER_SEC * 1000.0; // convert to ms
            total_latency += current_latency;
            printf("Client %d received response in %.2f ms\n", data->client_id, current_latency);
        } else {
            packets_lost++;
        }

        // Sleep for a short duration before sending the next packet
        usleep(100000); // 100 ms
    }

    data->latency = (packets_sent > 0) ? (double)total_latency / packets_sent : 0;
    printf("Client %d: avg latency = %.2f ms, packets lost = %d/%d\n",
           data->client_id, data->latency, packets_lost, packets_sent);

    close(data->socket);
    pthread_exit(NULL);
}

int main() {
    pthread_t clients[MAX_CLIENTS];
    ClientData client_data[MAX_CLIENTS];

    // Create multiple clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_data[i].client_id = i + 1;
        pthread_create(&clients[i], NULL, client_function, (void *)&client_data[i]);
    }

    // Wait for all clients to finish
    for (int i = 0; i < MAX_CLIENTS; i++) {
        pthread_join(clients[i], NULL);
    }

    return 0;
}