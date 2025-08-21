//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define NUM_CLIENTS 5
#define PACKET_COUNT 10
#define BUFFER_SIZE 1024

typedef struct {
    int client_id;
    int packets_sent;
    int packets_received;
    double total_latency;
} ClientData;

void* client_function(void* arg) {
    ClientData* data = (ClientData*)arg;
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    // Server address setup
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    for (int i = 0; i < PACKET_COUNT; i++) {
        snprintf(buffer, sizeof(buffer), "Packet %d from Client %d", i, data->client_id);
        clock_t send_time = clock();
        
        // Send packet
        sendto(sock, buffer, strlen(buffer), MSG_CONFIRM, (const struct sockaddr*)&server_addr, sizeof(server_addr));
        data->packets_sent++;

        // Wait for response
        struct sockaddr_in response_addr;
        socklen_t addr_len = sizeof(response_addr);
        if (recvfrom(sock, buffer, BUFFER_SIZE, MSG_WAITALL, (struct sockaddr*)&response_addr, &addr_len) > 0) {
            clock_t recv_time = clock();
            data->packets_received++;
            double latency = (double)(recv_time - send_time) / CLOCKS_PER_SEC * 1000; // Convert to ms
            data->total_latency += latency;
            printf("Client %d received response: %s | Latency: %.2f ms\n", data->client_id, buffer, latency);
        } else {
            printf("Client %d missed a packet\n", data->client_id);
        }

        usleep(100000); // wait 100ms before sending the next packet
    }

    close(sock);
    return NULL;
}

int main() {
    pthread_t clients[NUM_CLIENTS];
    ClientData client_data[NUM_CLIENTS];

    // Initialize client data
    for (int i = 0; i < NUM_CLIENTS; i++) {
        client_data[i].client_id = i + 1;
        client_data[i].packets_sent = 0;
        client_data[i].packets_received = 0;
        client_data[i].total_latency = 0.0;
    }

    // Create client threads
    for (int i = 0; i < NUM_CLIENTS; i++) {
        if (pthread_create(&clients[i], NULL, client_function, (void*)&client_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_CLIENTS; i++) {
        pthread_join(clients[i], NULL);
    }

    // Print summary results
    printf("\nSummary Results:\n");
    for (int i = 0; i < NUM_CLIENTS; i++) {
        double avg_latency = client_data[i].packets_received > 0 ? 
                             client_data[i].total_latency / client_data[i].packets_received : 0;
        printf("Client %d: Sent: %d, Received: %d, Avg. Latency: %.2f ms\n", 
               client_data[i].client_id, client_data[i].packets_sent, 
               client_data[i].packets_received, avg_latency);
    }

    return 0;
}