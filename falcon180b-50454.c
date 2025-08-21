//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SUBNETS 1024
#define MAX_SUBNET_SIZE 32

struct subnet {
    char name[64];
    int size;
    int mask;
    int num_hosts;
    int num_subnets;
    struct subnet *child[2];
};

struct subnet *root = NULL;

void add_subnet(char *name, int size) {
    struct subnet *subnet = root;
    int i = 0;

    while (subnet!= NULL && i < strlen(name)) {
        if (name[i] == '.') {
            subnet = subnet->child[name[i+1] - '0'];
        } else {
            subnet = subnet->child[name[i] - '0'];
        }
        i++;
    }

    if (subnet == NULL) {
        subnet = (struct subnet *)malloc(sizeof(struct subnet));
        strcpy(subnet->name, name);
        subnet->size = size;
        subnet->mask = ~((1 << size) - 1);
        subnet->num_hosts = ~subnet->mask;
        subnet->num_subnets = (int)pow(2.0, (double)size);
        subnet->child[0] = NULL;
        subnet->child[1] = NULL;

        if (root == NULL) {
            root = subnet;
        } else {
            int j;
            for (j = 0; j < strlen(name); j++) {
                if (name[j] == '.') {
                    break;
                }
                char c = name[j];
                int k = c - '0';
                while (subnet->child[k]!= NULL) {
                    subnet = subnet->child[k];
                }
                subnet->child[k] = subnet;
            }
        }
    }
}

void print_subnet(struct subnet *subnet, int depth) {
    if (subnet == NULL) {
        return;
    }

    int i;
    for (i = 0; i < depth; i++) {
        printf("  ");
    }

    printf("%-32s %d (%d hosts, %d subnets)\n", subnet->name, subnet->size, subnet->num_hosts, subnet->num_subnets);

    if (subnet->child[0]!= NULL) {
        print_subnet(subnet->child[0], depth+1);
    }

    if (subnet->child[1]!= NULL) {
        print_subnet(subnet->child[1], depth+1);
    }
}

int main() {
    add_subnet("192.168.0.0", 24);
    add_subnet("10.0.0.0", 8);
    add_subnet("172.16.0.0", 16);

    print_subnet(root, 0);

    return 0;
}