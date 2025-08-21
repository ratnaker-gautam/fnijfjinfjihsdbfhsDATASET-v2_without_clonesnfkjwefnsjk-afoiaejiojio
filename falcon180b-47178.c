//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBNETS 100
#define MAX_IP_LEN 16
#define MAX_SUBNET_LEN 16

typedef struct {
    char ip[MAX_IP_LEN];
    char mask[MAX_SUBNET_LEN];
    char broadcast[MAX_IP_LEN];
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char *ip, char *mask) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    subnet_t *s = &subnets[num_subnets];
    strcpy(s->ip, ip);
    strcpy(s->mask, mask);

    char *dot = strrchr(s->ip, '.');
    int prefix_len = strlen(s->mask) - 1;

    if (prefix_len > 32) {
        printf("Error: Invalid subnet mask.\n");
        return;
    }

    int i = atoi(s->ip + (dot - s->ip));
    s->broadcast[0] = '\0';
    sprintf(s->broadcast, "%d.%d.%d.%d", i >> 24, (i >> 16) & 0xFF, (i >> 8) & 0xFF, i & 0xFF);

    num_subnets++;
}

void print_subnets() {
    if (num_subnets == 0) {
        printf("No subnets added.\n");
        return;
    }

    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s/%d -> %s\n", subnets[i].ip, strlen(subnets[i].mask), subnets[i].broadcast);
    }
}

int main() {
    add_subnet("192.168.0.0", "255.255.255.0");
    add_subnet("10.0.0.0", "255.0.0.0");
    print_subnets();

    return 0;
}