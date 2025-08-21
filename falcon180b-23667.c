//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10

typedef struct {
    char name[20];
    int num_hosts;
    int num_subnets;
    int mask;
} Subnet;

void add_subnet(Subnet *subnets, int num_subnets, char *name, int num_hosts, int mask) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }
    strcpy(subnets[num_subnets].name, name);
    subnets[num_subnets].num_hosts = num_hosts;
    subnets[num_subnets].num_subnets = num_hosts / (int) pow(2, (int) log2(num_hosts));
    subnets[num_subnets].mask = mask;
    num_subnets++;
}

void print_subnets(Subnet *subnets, int num_subnets) {
    printf("Subnet Name\tNumber of Hosts\tNumber of Subnets\tSubnet Mask\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%-20s\t%d\t\t%d\t\t%d\n", subnets[i].name, subnets[i].num_hosts, subnets[i].num_subnets, subnets[i].mask);
    }
}

int main() {
    Subnet subnets[MAX_SUBNETS];
    int num_subnets = 0;
    char input[100];
    while (1) {
        printf("\nEnter subnet name (or 'done' to finish): ");
        scanf("%s", input);
        if (strcmp(input, "done") == 0) {
            break;
        }
        char *name = strtok(input, " ");
        int num_hosts = atoi(strtok(NULL, " "));
        int mask = atoi(strtok(NULL, " "));
        add_subnet(subnets, num_subnets, name, num_hosts, mask);
    }
    print_subnets(subnets, num_subnets);
    return 0;
}