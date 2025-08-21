//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 256

typedef struct subnet {
    char name[32];
    char ip[16];
    char mask[16];
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char* name, char* ip, char* mask) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[num_subnets].name, name, 31);
    strncpy(subnets[num_subnets].ip, ip, 15);
    strncpy(subnets[num_subnets].mask, mask, 15);

    num_subnets++;
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s (%s/%d)\n", subnets[i].name, subnets[i].ip, atoi(subnets[i].mask));
    }
}

int main() {
    char input[1024];
    char* token;

    printf("Welcome to the Subnet Calculator!\n");
    printf("Enter subnet information in the following format:\n");
    printf("name ip/mask\n");
    printf("---- -------\n");

    while (fgets(input, sizeof(input), stdin)) {
        token = strtok(input, " ");
        if (token == NULL) continue;

        if (num_subnets >= MAX_SUBNETS) {
            printf("Error: Maximum number of subnets reached.\n");
            break;
        }

        add_subnet(token, strtok(NULL, " "), strtok(NULL, " "));
    }

    print_subnets();

    return 0;
}