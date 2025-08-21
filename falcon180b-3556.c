//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32

typedef struct {
    char ip[16];
    char netmask[16];
    char broadcast[16];
    int num_hosts;
    int subnet_size;
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char *ip, char *netmask) {
    int i;
    subnet_t *s;

    for (i = 0; i < num_subnets; i++) {
        if (strcmp(subnets[i].ip, ip) == 0) {
            // subnet already exists
            return;
        }
    }

    s = &subnets[num_subnets];
    strcpy(s->ip, ip);
    strcpy(s->netmask, netmask);

    int j;
    for (j = 0; j < strlen(netmask); j++) {
        if (netmask[j] == '.' || netmask[j] == ':') {
            netmask[j] = '\0';
        }
    }

    sscanf(netmask, "%d", &s->subnet_size);

    s->num_hosts = (int)pow(2, (32 - s->subnet_size)) - 2;
    s->broadcast[strlen(s->ip) - 1] = '0';
    s->broadcast[strlen(s->ip) - 2] = '1';
    s->broadcast[strlen(s->ip) - 3] = '.';
    s->broadcast[strlen(s->ip) - 4] = '.';
    strcat(s->broadcast, &netmask[strlen(s->ip) - 3]);

    num_subnets++;
}

void print_subnets() {
    int i;

    for (i = 0; i < num_subnets; i++) {
        printf("Subnet %d:\n", i + 1);
        printf("IP Address: %s\n", subnets[i].ip);
        printf("Netmask: %s\n", subnets[i].netmask);
        printf("Broadcast: %s\n", subnets[i].broadcast);
        printf("Number of Hosts: %d\n", subnets[i].num_hosts);
        printf("\n");
    }
}

int main() {
    char ip[16];
    char netmask[16];
    int i;

    printf("Enter IP Address: ");
    scanf("%s", ip);

    printf("Enter Netmask: ");
    scanf("%s", netmask);

    add_subnet(ip, netmask);

    printf("Subnets:\n");
    print_subnets();

    return 0;
}