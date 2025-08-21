//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_WIFI_NETWORKS 10
#define MAX_WIFI_DATA_SIZE 1024

typedef struct {
    char ssid[32];
    int signal_strength;
} wifi_network_t;

void *wifi_scan_thread(void *arg) {
    pthread_t thread_id = pthread_self();
    printf("Thread %lu started\n", (unsigned long) thread_id);

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return NULL;
    }

    char buffer[MAX_WIFI_DATA_SIZE];
    memset(buffer, 0, MAX_WIFI_DATA_SIZE);

    while (1) {
        int bytes_received = recv(sock, buffer, MAX_WIFI_DATA_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }

        char *token = strtok(buffer, "\n");
        while (token!= NULL) {
            if (strncmp(token, "SSID=", 5) == 0) {
                strncpy(token + 5, &token[5], 32);
                wifi_network_t network;
                strcpy(network.ssid, token);
                send(thread_id, &network, sizeof(wifi_network_t), 0);
            }
            token = strtok(NULL, "\n");
        }
    }

    close(sock);
    return NULL;
}

void *wifi_strength_thread(void *arg) {
    pthread_t thread_id = pthread_self();
    printf("Thread %lu started\n", (unsigned long) thread_id);

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return NULL;
    }

    while (1) {
        wifi_network_t network;
        int bytes_received = recv(sock, &network, sizeof(wifi_network_t), 0);
        if (bytes_received <= 0) {
            break;
        }

        int strength = network.signal_strength;
        printf("Network %s has signal strength %d\n", network.ssid, strength);
    }

    close(sock);
    return NULL;
}

int main() {
    pthread_t thread_id[2];

    int result = pthread_create(&thread_id[0], NULL, wifi_scan_thread, NULL);
    if (result!= 0) {
        printf("Error creating thread 0\n");
        return 1;
    }

    result = pthread_create(&thread_id[1], NULL, wifi_strength_thread, NULL);
    if (result!= 0) {
        printf("Error creating thread 1\n");
        return 1;
    }

    pthread_join(thread_id[0], NULL);
    pthread_join(thread_id[1], NULL);

    return 0;
}