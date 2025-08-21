//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <errno.h>

#define MAX_RULES 20
#define BUF_SIZE 65536

typedef struct {
    char ip[INET_ADDRSTRLEN]; // Filtered IP
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *ip) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip, ip, INET_ADDRSTRLEN);
        rule_count++;
        printf("Added rule: %s\n", ip);
    } else {
        printf("Rule limit reached!\n");
    }
}

int is_blocked(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return 1; // Blocked
        }
    }
    return 0; // Not blocked
}

void print_rules() {
    printf("Current Rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf(" - %s\n", rules[i].ip);
    }
}

void start_sniffer() {
    int sock_raw;
    struct sockaddr saddr;
    struct sockaddr_in *ip_hdr;
    char buffer[BUF_SIZE];

    sock_raw = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock_raw < 0) {
        perror("Socket creation failed");
        return;
    }

    while (1) {
        socklen_t saddr_len = sizeof(saddr);
        int packet_size = recvfrom(sock_raw, buffer, BUF_SIZE, 0, &saddr, &saddr_len);
        if (packet_size < 0) {
            perror("Receive failed");
            continue;
        }

        ip_hdr = (struct sockaddr_in *)buffer;
        char *src_ip = inet_ntoa(ip_hdr->sin_addr);

        if (is_blocked(src_ip)) {
            printf("Blocked IP: %s\n", src_ip);
            continue; // Skip processing this packet
        }

        printf("Allowed IP: %s\n", src_ip);
        // Further processing can be done here
    }
}

int main() {
    // Example rules (these can also be taken from user input)
    add_rule("192.168.1.10");
    add_rule("10.0.0.5");
    add_rule("172.16.0.8");

    print_rules();

    printf("Starting packet sniffer...\n");
    start_sniffer();

    return 0;
}