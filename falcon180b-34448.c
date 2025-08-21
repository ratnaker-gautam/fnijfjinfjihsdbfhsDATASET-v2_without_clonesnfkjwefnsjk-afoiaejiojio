//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PEERS 10
#define MAX_PEER_NAME_LEN 20
#define MAX_QOS_DATA_LEN 100

typedef struct {
    char name[MAX_PEER_NAME_LEN];
    int qos_data[MAX_QOS_DATA_LEN];
} peer_t;

int main() {

    // Initialize the peers
    peer_t peers[MAX_PEERS];
    memset(peers, 0, sizeof(peers));

    // Add some peers
    strcpy(peers[0].name, "Watson");
    peers[0].qos_data[0] = 80; // Voice Quality
    peers[0].qos_data[1] = 50; // Video Quality
    peers[0].qos_data[2] = 100; // Data Transfer Rate

    strcpy(peers[1].name, "Holmes");
    peers[1].qos_data[0] = 90; // Voice Quality
    peers[1].qos_data[1] = 80; // Video Quality
    peers[1].qos_data[2] = 200; // Data Transfer Rate

    // Simulate network traffic
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < MAX_PEERS; j++) {
            if (strcmp(peers[j].name, "Holmes") == 0) {
                // Give priority to Holmes
                peers[j].qos_data[0] += 5;
                peers[j].qos_data[1] += 10;
                peers[j].qos_data[2] += 20;
            } else if (strcmp(peers[j].name, "Watson") == 0) {
                // Reduce quality for Watson
                peers[j].qos_data[0] -= 5;
                peers[j].qos_data[1] -= 10;
                peers[j].qos_data[2] -= 20;
            }
        }
    }

    // Print the results
    printf("QoS Data:\n");
    printf("Peer Name\tVoice Quality\tVideo Quality\tData Transfer Rate\n");
    for (i = 0; i < MAX_PEERS; i++) {
        if (strcmp(peers[i].name, "")!= 0) {
            printf("%s\t%d%%\t%d%%\t%d Kbps\n", peers[i].name, peers[i].qos_data[0], peers[i].qos_data[1], peers[i].qos_data[2]);
        }
    }

    return 0;
}