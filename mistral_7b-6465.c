//MISTRAL-7B DATASET v1.0 Category: Firewall ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_ALLOWED_IPS 10
#define ALLOWED_IPS_LEN 16

char *allowed_ips[MAX_ALLOWED_IPS];
int num_allowed_ips = 0;

void add_allowed_ip(const char *ip) {
    if (num_allowed_ips >= MAX_ALLOWED_IPS) {
        fprintf(stderr, "Maximum number of allowed IPs reached\n");
        return;
    }

    size_t ip_len = strlen(ip);
    if (ip_len >= ALLOWED_IPS_LEN || ip_len < INET_ADDRSTRLEN) {
        fprintf(stderr, "Invalid IP length: %zu\n", ip_len);
        return;
    }

    char *new_ip = malloc(ip_len + 1);
    strcpy(new_ip, ip);
    allowed_ips[num_allowed_ips] = new_ip;
    num_allowed_ips++;
}

void check_ip(const char *ip) {
    for (int i = 0; i < num_allowed_ips; i++) {
        if (strcmp(allowed_ips[i], ip) == 0) {
            printf("Allowed IP: %s\n", ip);
            return;
        }
    }

    printf("Denied IP: %s\n", ip);
}

int main() {
    add_allowed_ip("192.168.1.1");
    add_allowed_ip("10.0.0.1");

    char ip[INET_ADDRSTRLEN];

    while (fgets(ip, sizeof(ip), stdin) != NULL) {
        size_t ip_len = strlen(ip);
        if (ip_len >= INET_ADDRSTRLEN) {
            sscanf(ip, "%s", ip);
            check_ip(ip);
        }
    }

    return 0;
}