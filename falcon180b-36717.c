//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK_SIZE 16

typedef struct {
    char *subnet;
    char *mask;
} Subnet;

Subnet *subnets = NULL;
int num_subnets = 0;

void add_subnet(char *subnet, char *mask) {
    Subnet *new_subnet = malloc(sizeof(Subnet));
    strncpy(new_subnet->subnet, subnet, MAX_SUBNET_SIZE);
    strncpy(new_subnet->mask, mask, MAX_SUBNET_MASK_SIZE);
    subnets = realloc(subnets, sizeof(Subnet) * ++num_subnets);
    subnets[num_subnets - 1] = *new_subnet;
    free(new_subnet);
}

int main() {
    char input[1024];
    char *token;
    char *subnet = NULL;
    char *mask = NULL;

    printf("Enter subnet and mask in the format '192.168.0.0/24':\n");
    fgets(input, sizeof(input), stdin);

    token = strtok(input, " ");
    if (token == NULL || strcmp(token, "subnet")!= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    subnet = strtok(NULL, " ");
    if (subnet == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    token = strtok(NULL, " ");
    if (token == NULL || strcmp(token, "mask")!= 0) {
        printf("Invalid input.\n");
        return 1;
    }

    mask = strtok(NULL, " ");
    if (mask == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    if (strlen(subnet) > MAX_SUBNET_SIZE || strlen(mask) > MAX_SUBNET_MASK_SIZE) {
        printf("Subnet or mask is too long.\n");
        return 1;
    }

    add_subnet(subnet, mask);

    printf("Subnet: %s\n", subnets[0].subnet);
    printf("Mask: %s\n", subnets[0].mask);

    return 0;
}