//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HOSTS 100
#define MAX_HOST_NAME 50
#define MAX_SERVICES 100
#define MAX_SERVICE_NAME 50

typedef struct {
    char hostname[MAX_HOST_NAME];
    int port;
    char service_name[MAX_SERVICE_NAME];
} host_service;

host_service hosts[MAX_HOSTS];
int num_hosts = 0;

void add_host(char *hostname, int port, char *service_name) {
    if (num_hosts >= MAX_HOSTS) {
        printf("ERROR: Maximum number of hosts reached!\n");
        return;
    }
    strncpy(hosts[num_hosts].hostname, hostname, MAX_HOST_NAME);
    hosts[num_hosts].port = port;
    strncpy(hosts[num_hosts].service_name, service_name, MAX_SERVICE_NAME);
    num_hosts++;
}

void remove_host(int index) {
    if (index < 0 || index >= num_hosts) {
        printf("ERROR: Invalid host index!\n");
        return;
    }
    num_hosts--;
    for (int i = index; i < num_hosts; i++) {
        hosts[i] = hosts[i+1];
    }
}

void print_hosts() {
    printf("Hosts:\n");
    for (int i = 0; i < num_hosts; i++) {
        printf("%s:%d (%s)\n", hosts[i].hostname, hosts[i].port, hosts[i].service_name);
    }
}

int main() {
    add_host("localhost", 80, "HTTP");
    add_host("example.com", 443, "HTTPS");
    print_hosts();
    remove_host(1);
    print_hosts();
    return 0;
}