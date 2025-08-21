//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/ip.h>

#define MAX_RULES 100
#define PACKET_SIZE 4096

typedef struct {
    char src_ip[16];
    char dest_ip[16];
    int action; // 0: DENY, 1: ALLOW
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *src_ip, const char *dest_ip, int action) {
    if (rule_count >= MAX_RULES) {
        printf("Maximum number of rules reached!\n");
        return;
    }
    strncpy(rules[rule_count].src_ip, src_ip, 15);
    strncpy(rules[rule_count].dest_ip, dest_ip, 15);
    rules[rule_count].action = action;
    rule_count++;
    printf("Added Rule: %s -> %s [%s]\n", src_ip, dest_ip, action == 0 ? "DENY" : "ALLOW");
}

int check_packet(struct iphdr *ip_header) {
    char src_ip[16], dest_ip[16];
    sprintf(src_ip, "%d.%d.%d.%d", (ip_header->saddr & 0xFF), 
                                    (ip_header->saddr >> 8) & 0xFF, 
                                    (ip_header->saddr >> 16) & 0xFF, 
                                    (ip_header->saddr >> 24) & 0xFF);
    sprintf(dest_ip, "%d.%d.%d.%d", (ip_header->daddr & 0xFF), 
                                    (ip_header->daddr >> 8) & 0xFF, 
                                    (ip_header->daddr >> 16) & 0xFF, 
                                    (ip_header->daddr >> 24) & 0xFF);
                                    
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].src_ip, src_ip) == 0 && strcmp(rules[i].dest_ip, dest_ip) == 0) {
            printf("Packet from %s to %s is %s\n", src_ip, dest_ip, rules[i].action == 0 ? "DENIED" : "ALLOWED");
            return rules[i].action;
        }
    }
    
    // Default action if no rule matches
    printf("Packet from %s to %s is ALLOWED (no rules matched)\n", src_ip, dest_ip);
    return 1; // ALLOW by default
}

void* packet_sniffer(void* args) {
    int sockfd;
    char buffer[PACKET_SIZE];

    // Creating raw socket
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP)) < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    while (1) {
        struct sockaddr saddr;
        socklen_t saddr_len = sizeof(saddr);
        
        // Receive packets
        int packet_size = recvfrom(sockfd, buffer, PACKET_SIZE, 0, &saddr, &saddr_len);
        if (packet_size < 0) {
            perror("Packet receive failed");
            continue;
        }

        // Process IP header
        struct iphdr *ip_header = (struct iphdr*)buffer;
        check_packet(ip_header);
    }
    close(sockfd);
}

int main() {
    printf("Welcome to C Firewall! 🚀\n");

    // Adding some rules
    add_rule("192.168.1.10", "192.168.1.20", 0); // DENY
    add_rule("192.168.1.30", "192.168.1.40", 1); // ALLOW
    add_rule("10.0.0.5", "10.0.0.6", 1); // ALLOW

    // Starting the packet sniffer in a separate thread
    pthread_t sniffer_thread;
    if (pthread_create(&sniffer_thread, NULL, packet_sniffer, NULL) != 0) {
        perror("Thread creation failed");
        exit(EXIT_FAILURE);
    }

    // Main thread continues to run
    pthread_join(sniffer_thread, NULL);

    // Cleanup and exit (will never actually get here in this demo)
    printf("Exiting C Firewall. Remember - stay safe! 🔒\n");
    return 0;
}