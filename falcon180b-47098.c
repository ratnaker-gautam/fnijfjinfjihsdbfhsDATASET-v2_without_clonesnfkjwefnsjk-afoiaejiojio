//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 10

struct subnet {
    char name[64];
    int prefix;
    int hosts;
};

int main() {
    char input[1024];
    int num_subnets = 0;
    struct subnet subnets[MAX_SUBNETS];

    printf("Enter the IP address and prefix (e.g. 192.168.0.0/24):\n");
    fgets(input, sizeof(input), stdin);

    char *ip = strtok(input, " ");
    char *prefix = strtok(NULL, " ");

    if (ip == NULL || prefix == NULL) {
        printf("Invalid input\n");
        return 1;
    }

    int prefix_len = atoi(prefix);
    int num_hosts = (int)pow(2, 32 - prefix_len);

    printf("IP address: %s\n", ip);
    printf("Prefix length: %d\n", prefix_len);
    printf("Number of hosts: %d\n", num_hosts);

    printf("Enter the name for the first subnet:\n");
    fgets(input, sizeof(input), stdin);
    strcpy(subnets[num_subnets].name, input);
    subnets[num_subnets].prefix = prefix_len;
    subnets[num_subnets].hosts = num_hosts;
    num_subnets++;

    int i;
    for (i = 0; i < num_subnets; i++) {
        printf("Subnet %d:\n", i+1);
        printf("Name: %s\n", subnets[i].name);
        printf("Prefix length: %d\n", subnets[i].prefix);
        printf("Number of hosts: %d\n", subnets[i].hosts);
        printf("\n");
    }

    return 0;
}