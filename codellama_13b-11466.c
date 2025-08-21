//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: multivariable
// network_topology_mapper.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_LINE 1024
#define MAX_ROUTES 1024

// Structure to store information about a route
typedef struct {
    char source[16];
    char dest[16];
    char via[16];
} route_t;

// Function to read a file and store the routes in an array
int read_routes(char *filename, route_t *routes) {
    FILE *fp;
    char line[MAX_LINE];
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    while (fgets(line, MAX_LINE, fp) != NULL) {
        sscanf(line, "%15s %15s %15s", routes[i].source, routes[i].dest, routes[i].via);
        i++;
    }

    fclose(fp);
    return i;
}

// Function to print the routes
void print_routes(route_t *routes, int num_routes) {
    int i;

    for (i = 0; i < num_routes; i++) {
        printf("%s -> %s via %s\n", routes[i].source, routes[i].dest, routes[i].via);
    }
}

// Function to map the routes
void map_routes(route_t *routes, int num_routes) {
    int i, j;

    for (i = 0; i < num_routes; i++) {
        for (j = 0; j < num_routes; j++) {
            if (strcmp(routes[i].via, routes[j].dest) == 0) {
                printf("%s -> %s via %s\n", routes[i].source, routes[j].dest, routes[j].via);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    route_t routes[MAX_ROUTES];
    int num_routes;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    num_routes = read_routes(argv[1], routes);
    print_routes(routes, num_routes);
    map_routes(routes, num_routes);

    return 0;
}