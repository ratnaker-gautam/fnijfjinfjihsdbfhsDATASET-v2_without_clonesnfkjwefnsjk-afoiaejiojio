//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

struct host_info {
    char *hostname;
    char *ip_address;
    int port;
    struct host_info *next;
};

struct host_info *head = NULL;
struct host_info *tail = NULL;

int add_host(char *hostname, char *ip_address, int port) {
    struct host_info *new_host = malloc(sizeof(struct host_info));
    if (new_host == NULL) {
        return -1;
    }
    new_host->hostname = strdup(hostname);
    new_host->ip_address = strdup(ip_address);
    new_host->port = port;
    new_host->next = NULL;
    if (head == NULL) {
        head = new_host;
        tail = new_host;
    } else {
        tail->next = new_host;
        tail = new_host;
    }
    return 0;
}

void print_hosts() {
    struct host_info *current_host = head;
    while (current_host != NULL) {
        printf("%s %s %d\n", current_host->hostname, current_host->ip_address, current_host->port);
        current_host = current_host->next;
    }
}

void free_hosts() {
    struct host_info *current_host = head;
    while (current_host != NULL) {
        struct host_info *next_host = current_host->next;
        free(current_host->hostname);
        free(current_host->ip_address);
        free(current_host);
        current_host = next_host;
    }
    head = NULL;
    tail = NULL;
}

int main() {
    add_host("www.google.com", "172.217.12.142", 80);
    add_host("www.spotify.com", "172.217.12.240", 80);
    add_host("www.youtube.com", "172.217.12.238", 443);
    print_hosts();
    free_hosts();
    return 0;
}