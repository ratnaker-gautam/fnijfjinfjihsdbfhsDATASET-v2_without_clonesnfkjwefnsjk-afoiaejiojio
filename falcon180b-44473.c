//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18
#define MAX_PACKET_SIZE 4096
#define MAX_PACKETS 100

struct packet {
    char ssid[MAX_SSID_LEN];
    char bssid[MAX_BSSID_LEN];
    int signal_strength;
    int channel;
};

void *packet_handler(void *arg) {
    struct packet *packet = (struct packet *) arg;
    printf("SSID: %s\nBSSID: %s\nSignal Strength: %d\nChannel: %d\n\n", packet->ssid, packet->bssid, packet->signal_strength, packet->channel);
    return NULL;
}

int main() {
    pthread_t thread_id[MAX_PACKETS];
    int num_packets = 0;
    char buffer[MAX_PACKET_SIZE];
    struct packet packets[MAX_PACKETS];

    memset(packets, 0, sizeof(packets));

    printf("Wi-Fi Signal Strength Analyzer\n");

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_read = read(0, buffer, MAX_PACKET_SIZE);

        if (bytes_read <= 0) {
            break;
        }

        struct packet *packet = &packets[num_packets];
        num_packets++;

        strncpy(packet->ssid, buffer, MAX_SSID_LEN);
        strncpy(packet->bssid, buffer + 10, MAX_BSSID_LEN);
        packet->signal_strength = (int) (buffer[45] - 0x30);
        packet->channel = (int) (buffer[44] - 0x30);

        pthread_create(&thread_id[num_packets - 1], NULL, packet_handler, packet);
    }

    for (int i = 0; i < num_packets; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}