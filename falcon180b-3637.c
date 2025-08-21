//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

typedef struct {
    char subnet[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_MASK];
} subnet_t;

void parse_subnet(const char *subnet_str, subnet_t *subnet) {
    char *p;
    strcpy(subnet->subnet, subnet_str);
    p = strchr(subnet->subnet, '/');
    if (p == NULL) {
        subnet->mask[0] = '\0';
    } else {
        *p = '\0';
        strcpy(subnet->mask, p + 1);
    }
}

int is_valid_subnet(const char *subnet_str) {
    char *p;
    int i;
    p = strchr(subnet_str, '/');
    if (p == NULL) {
        return 0;
    }
    *p = '\0';
    for (i = 0; i < strlen(subnet_str); i++) {
        if (!isdigit(subnet_str[i])) {
            return 0;
        }
    }
    for (i = 0; i < strlen(p + 1); i++) {
        if (!isdigit(p[i])) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    int i, j, num_subnets;
    subnet_t subnets[MAX_SUBNETS];
    char input_buffer[1024];

    num_subnets = 0;

    while (1) {
        printf("Enter subnet (or 'done' to finish): ");
        fgets(input_buffer, sizeof(input_buffer), stdin);

        if (strcmp(input_buffer, "done") == 0) {
            break;
        }

        if (num_subnets >= MAX_SUBNETS) {
            printf("Error: too many subnets\n");
            continue;
        }

        if (!is_valid_subnet(input_buffer)) {
            printf("Error: invalid subnet\n");
            continue;
        }

        parse_subnet(input_buffer, &subnets[num_subnets]);
        num_subnets++;
    }

    printf("Subnets:\n");
    for (i = 0; i < num_subnets; i++) {
        printf("%s/%s\n", subnets[i].subnet, subnets[i].mask);
    }

    return 0;
}