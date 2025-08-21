//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define BUF_SIZE 1024

// Struct to store device information
typedef struct {
    char name[64];
    char mac[18];
    int signal_strength;
} device_t;

void print_devices(device_t devices[], int num_devices) {
    printf("Found %d devices:\n", num_devices);
    for (int i = 0; i < num_devices; i++) {
        printf("Name: %s\nMAC: %s\nSignal Strength: %d\n", devices[i].name, devices[i].mac, devices[i].signal_strength);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in si_other;
    memset(&si_other, 0, sizeof(si_other));

    int opt = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt)) < 0) {
        printf("Error setting broadcast option\n");
        return 1;
    }

    char buf[BUF_SIZE];
    strcpy(buf, "DISCOVER");

    int len = strlen(buf);
    if (sendto(sock, buf, len, 0, (struct sockaddr *)&si_other, sizeof(si_other)) < 0) {
        printf("Error sending discover packet\n");
        return 1;
    }

    device_t devices[MAX_DEVICES];
    int num_devices = 0;

    while (num_devices < MAX_DEVICES) {
        memset(buf, 0, BUF_SIZE);
        int res = recvfrom(sock, buf, BUF_SIZE, 0, (struct sockaddr *)&si_other, &len);

        if (res < 0) {
            printf("Error receiving packet\n");
            return 1;
        }

        char *name = strtok(buf, " ");
        char *mac = strtok(NULL, " ");
        int signal_strength = atoi(strtok(NULL, " "));

        strcpy(devices[num_devices].name, name);
        strcpy(devices[num_devices].mac, mac);
        devices[num_devices].signal_strength = signal_strength;

        num_devices++;
    }

    print_devices(devices, num_devices);

    close(sock);
    return 0;
}