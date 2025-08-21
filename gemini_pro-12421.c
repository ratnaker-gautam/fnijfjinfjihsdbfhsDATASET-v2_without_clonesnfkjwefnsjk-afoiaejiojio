//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: medieval
// Ye Olde Network Topology Mapper

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>

#define MAXHOSTS 100
#define MAXPORTS 100

struct host {
    int ip;
    int port;
    char name[256];
};

struct topology {
    int num_hosts;
    struct host hosts[MAXHOSTS];
};

int main() {
    struct topology topology;
    topology.num_hosts = 0;

    // Read in the hosts from a file
    FILE *f = fopen("hosts.txt", "r");
    if (f == NULL) {
        perror("Error opening hosts file");
        return EXIT_FAILURE;
    }

    char line[256];
    while (fgets(line, sizeof(line), f) != NULL) {
        // Parse the line
        char *token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(topology.hosts[topology.num_hosts].name, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        topology.hosts[topology.num_hosts].ip = atoi(token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }
        topology.hosts[topology.num_hosts].port = atoi(token);

        topology.num_hosts++;
    }

    fclose(f);

    // Print out the network topology
    printf("Network Topology:\n");
    for (int i = 0; i < topology.num_hosts; i++) {
        printf("%s (%d.%d.%d.%d:%d)\n",
            topology.hosts[i].name,
            (topology.hosts[i].ip >> 24) & 0xFF,
            (topology.hosts[i].ip >> 16) & 0xFF,
            (topology.hosts[i].ip >> 8) & 0xFF,
            topology.hosts[i].ip & 0xFF,
            topology.hosts[i].port);
    }

    return EXIT_SUCCESS;
}