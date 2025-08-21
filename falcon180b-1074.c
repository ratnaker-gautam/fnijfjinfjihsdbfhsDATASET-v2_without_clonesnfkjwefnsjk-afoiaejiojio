//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netdb.h>
#include <time.h>

#define MAX_HOSTS 100
#define MAX_PORTS 100

struct host {
    char name[64];
    int num_ports;
    struct port *ports;
};

struct port {
    int number;
    char name[64];
    struct host *host;
};

int num_hosts = 0;
int num_ports = 0;
struct host hosts[MAX_HOSTS];
struct port ports[MAX_PORTS];

void add_host(char *name) {
    struct host *host = &hosts[num_hosts++];
    strcpy(host->name, name);
    host->num_ports = 0;
    host->ports = NULL;
}

void add_port(char *name, int number, struct host *host) {
    if (num_ports >= MAX_PORTS) {
        printf("Error: Maximum number of ports reached.\n");
        exit(1);
    }
    struct port *port = &ports[num_ports++];
    strcpy(port->name, name);
    port->number = number;
    port->host = host;
}

void print_hosts() {
    printf("Hosts:\n");
    for (int i = 0; i < num_hosts; i++) {
        printf("  %s\n", hosts[i].name);
    }
}

void print_ports() {
    printf("Ports:\n");
    for (int i = 0; i < num_ports; i++) {
        printf("  %s:%d on %s\n", ports[i].name, ports[i].number, ports[i].host->name);
    }
}

int main() {
    add_host("localhost");
    add_port("HTTP", 80, &hosts[0]);
    add_port("HTTPS", 443, &hosts[0]);
    add_host("example.com");
    add_port("SMTP", 25, &hosts[1]);
    add_port("IMAP", 143, &hosts[1]);
    print_hosts();
    print_ports();
    return 0;
}