//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_THREADS 2
#define IP_LENGTH 16
#define MASK_LENGTH 16

typedef struct {
    char ip[IP_LENGTH];
    char mask[MASK_LENGTH];
    struct in_addr subnet_addr;
    struct in_addr broadcast_addr;
    int num_of_hosts;
} SubnetData;

void *calculate_subnet(void *arg) {
    SubnetData *data = (SubnetData *)arg;
    
    struct in_addr ip_addr;
    inet_aton(data->ip, &ip_addr);

    struct in_addr mask_addr;
    inet_aton(data->mask, &mask_addr);

    // Calculate subnet address
    data->subnet_addr.s_addr = ip_addr.s_addr & mask_addr.s_addr;
    
    // Calculate broadcast address
    data->broadcast_addr.s_addr = data->subnet_addr.s_addr | ~mask_addr.s_addr;

    // Calculate number of hosts
    int mask_value = (int)(~mask_addr.s_addr >> 31) + 1; // bitwise tricks
    data->num_of_hosts = (1 << (32 - mask_value)) - 2; // For usable hosts

    return NULL;
}

void *get_input(void *arg) {
    SubnetData *data = (SubnetData *)arg;

    printf("Enter IP address (e.g., 192.168.1.1): ");
    fgets(data->ip, IP_LENGTH, stdin);
    data->ip[strcspn(data->ip, "\n")] = 0; // Remove newline

    printf("Enter Subnet Mask (e.g., 255.255.255.0): ");
    fgets(data->mask, MASK_LENGTH, stdin);
    data->mask[strcspn(data->mask, "\n")] = 0; // Remove newline

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    SubnetData data;

    // Start input thread
    if (pthread_create(&threads[0], NULL, get_input, (void *)&data) != 0) {
        fprintf(stderr, "Error creating thread for input\n");
        return 1;
    }

    // Wait for input to be completed
    pthread_join(threads[0], NULL);

    // Start calculation thread
    if (pthread_create(&threads[1], NULL, calculate_subnet, (void *)&data) != 0) {
        fprintf(stderr, "Error creating thread for calculation\n");
        return 1;
    }

    // Wait for calculation to be completed
    pthread_join(threads[1], NULL);

    // Display results
    printf("Input IP Address: %s\n", data.ip);
    printf("Input Subnet Mask: %s\n", data.mask);
    printf("Subnet Address: %s\n", inet_ntoa(data.subnet_addr));
    printf("Broadcast Address: %s\n", inet_ntoa(data.broadcast_addr));
    printf("Number of Usable Hosts: %d\n", data.num_of_hosts);

    return 0;
}