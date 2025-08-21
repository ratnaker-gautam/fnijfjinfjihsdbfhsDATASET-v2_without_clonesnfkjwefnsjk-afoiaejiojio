//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_RULES 10
#define BUFFER_SIZE 1024

typedef struct {
    char ip[16]; // For IPv4
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void load_rules() {
    // In a real application, you might read this from a config file.
    snprintf(rules[0].ip, sizeof(rules[0].ip), "192.168.1.100"); // Block a specific IP
    snprintf(rules[1].ip, sizeof(rules[1].ip), "10.0.0.5"); // Another blocked IP
    rule_count = 2; // Update rule count
}

int is_blocked(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return 1; // IP is blocked
        }
    }
    return 0; // IP is allowed
}

void log_event(const char *event) {
    FILE *logfile = fopen("firewall.log", "a");
    if (!logfile) {
        perror("Could not open log file");
        return;
    }
    fprintf(logfile, "%s\n", event);
    fclose(logfile);
}

void monitor_traffic() {
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int sockfd;

    // Create a raw socket
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("Monitoring traffic...\n");
    
    // Listen for packets
    while (1) {
        ssize_t bytes = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&client_addr, &addr_len);
        if (bytes < 0) {
            perror("Error on recvfrom");
            continue;
        }

        // Convert IP address to string
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));

        if (is_blocked(ip)) {
            printf("Blocked packet from: %s\n", ip);
            log_event("Blocked packet");

            // Normally, we would drop the packet, but we're just logging for this demo.
        } else {
            printf("Allowed packet from: %s\n", ip);
            log_event("Allowed packet");
        }
    }

    close(sockfd);
}

void print_usage(const char *prog_name) {
    printf("Usage: %s\n", prog_name);
    printf("This program will monitor TCP traffic and block specified IPs.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 1) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    load_rules();
    monitor_traffic();

    return EXIT_SUCCESS;
}