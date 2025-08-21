//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32

typedef struct {
    char ip[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_SIZE];
    int num_hosts;
} subnet_t;

void *thread_func(void *param) {
    int thread_id = (int)param;
    char subnet_ip[MAX_SUBNET_SIZE];
    int subnet_mask = 0;
    int num_hosts = 0;

    // Generate subnet IP
    sprintf(subnet_ip, "192.168.%d.0", thread_id);

    // Calculate subnet mask based on number of hosts
    while (num_hosts < MAX_SUBNETS) {
        subnet_mask++;
        int num_subnets = (int)pow(2, subnet_mask);
        if (num_subnets >= num_hosts) {
            break;
        }
    }

    // Convert subnet mask to string format
    char subnet_mask_str[MAX_SUBNET_SIZE];
    sprintf(subnet_mask_str, "255.255.%d.0", subnet_mask);

    // Print subnet details
    printf("Thread %d: Subnet IP: %s, Subnet Mask: %s, Number of Hosts: %d\n", thread_id, subnet_ip, subnet_mask_str, num_hosts);

    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}