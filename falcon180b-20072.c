//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32

typedef struct {
    char name[16];
    char ip[16];
    char mask[16];
    char broadcast[16];
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char *name, char *ip, char *mask) {
    strcpy(subnets[num_subnets].name, name);
    strcpy(subnets[num_subnets].ip, ip);
    strcpy(subnets[num_subnets].mask, mask);
    num_subnets++;
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s - %s/%d\n", subnets[i].name, subnets[i].ip, atoi(subnets[i].mask));
    }
}

int main() {
    char input[1024];
    char *token;

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Missing subnet name\n");
                continue;
            }

            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Missing subnet IP\n");
                continue;
            }

            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Missing subnet mask\n");
                continue;
            }

            add_subnet(token, token, token);
        } else if (strcmp(token, "print") == 0) {
            print_subnets();
        } else {
            printf("Error: Invalid command\n");
        }
    }

    return 0;
}