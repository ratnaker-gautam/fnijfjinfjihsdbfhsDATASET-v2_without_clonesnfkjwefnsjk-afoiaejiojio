//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32

struct subnet {
    char name[MAX_SUBNET_SIZE];
    int size;
    int mask;
};

int num_subnets = 0;
struct subnet subnets[MAX_SUBNETS];

void add_subnet(char *name, int size) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Too many subnets.\n");
        exit(1);
    }

    strncpy(subnets[num_subnets].name, name, MAX_SUBNET_SIZE-1);
    subnets[num_subnets].size = size;
    subnets[num_subnets].mask = (1 << size) - 1;

    printf("Added subnet %s with size %d\n", name, size);

    num_subnets++;
}

int main() {
    char input[1024];
    char *token;

    while (fgets(input, sizeof(input), stdin)) {
        token = strtok(input, " \t\n");
        if (token == NULL)
            continue;

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " \t\n");
            if (token == NULL) {
                printf("Error: Missing subnet name.\n");
                continue;
            }

            add_subnet(token, atoi(strtok(NULL, " \t\n")));
        } else if (strcmp(token, "list") == 0) {
            for (int i = 0; i < num_subnets; i++) {
                printf("%s (%d bits)\n", subnets[i].name, subnets[i].size);
            }
        } else {
            printf("Error: Unknown command.\n");
        }
    }

    return 0;
}