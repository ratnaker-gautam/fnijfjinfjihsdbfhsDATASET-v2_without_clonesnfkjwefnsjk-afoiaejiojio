//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/ip.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RULE_SIZE 10

// Structure to define a rule
typedef struct {
    char action[10]; // "ALLOW" or "BLOCK"
    char ip[16];     // IP address to allow/block
} Rule;

// Array to hold the firewall rules
Rule rules[RULE_SIZE];
int rule_count = 0;

// Function to add rules
void add_rule(const char *action, const char *ip) {
    if (rule_count < RULE_SIZE) {
        strcpy(rules[rule_count].action, action);
        strcpy(rules[rule_count].ip, ip);
        rule_count++;
        printf("Rule added: %s %s\n", action, ip);
    } else {
        printf("Rule limit reached!\n");
    }
}

// Function to check if a packet is allowed based on the rules
int check_packet(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return strcmp(rules[i].action, "ALLOW") == 0 ? 1 : 0; // 1 for ALLOW, 0 for BLOCK
        }
    }
    return 1; // Default to ALLOW if no rule matches
}

// Function to create a simple UDP server
void start_firewall() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    char buffer[BUFFER_SIZE];

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    memset(&client_addr, 0, sizeof(client_addr));

    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall is running and listening on port %d...\n", PORT);

    while (1) {
        addr_len = sizeof(client_addr);
        int n = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE, 0, (struct sockaddr *)&client_addr, &addr_len);
        buffer[n] = '\0';

        char *client_ip = inet_ntoa(client_addr.sin_addr);
        printf("Packet received from %s: %s\n", client_ip, buffer);

        // Check the packet against the rules
        if (check_packet(client_ip)) {
            printf("Packet allowed from %s\n", client_ip);
            // Here you could implement your logic to process the packet
        } else {
            printf("Packet blocked from %s\n", client_ip);
            // Here you could implement your logic to drop the packet
        }
    }

    close(sockfd);
}

int main() {
    // Adding some sample rules
    add_rule("ALLOW", "192.168.1.10");
    add_rule("BLOCK", "192.168.1.20");

    // Start the firewall
    start_firewall();

    return 0;
}