//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define MAX_RULES 100
#define MAX_BUFFER_SIZE 1024
#define PORT 8080

typedef struct {
    char src_ip[16];
    char dest_ip[16];
    int src_port;
    int dest_port;
    char action[10]; // Allow or Deny
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *src_ip, const char *dest_ip, int src_port, int dest_port, const char *action) {
    if (rule_count >= MAX_RULES) {
        printf("Cannot add more rules. Maximum limit reached.\n");
        return;
    }
    strcpy(rules[rule_count].src_ip, src_ip);
    strcpy(rules[rule_count].dest_ip, dest_ip);
    rules[rule_count].src_port = src_port;
    rules[rule_count].dest_port = dest_port;
    strcpy(rules[rule_count].action, action);
    rule_count++;
    printf("Rule added: %s -> %s:%d:%d [%s]\n", src_ip, dest_ip, src_port, dest_port, action);
}

int check_rule(char *src_ip, char *dest_ip, int src_port, int dest_port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].src_ip, src_ip) == 0 &&
            strcmp(rules[i].dest_ip, dest_ip) == 0 &&
            rules[i].src_port == src_port &&
            rules[i].dest_port == dest_port) {
            return strcmp(rules[i].action, "Allow") == 0 ? 1 : -1;
        }
    }
    return 0; // No matching rule found
}

void log_attack(char *src_ip, char *dest_ip, int src_port, int dest_port) {
    FILE *logFile = fopen("intrusion_log.txt", "a");
    fprintf(logFile, "Intrusion detected: %s -> %s:%d:%d\n", src_ip, dest_ip, src_port, dest_port);
    fclose(logFile);
    printf("Attack logged: %s -> %s:%d:%d\n", src_ip, dest_ip, src_port, dest_port);
}

int main() {
    // Sample rules for the intrusion detection system
    add_rule("192.168.1.100", "192.168.1.200", 12345, 80, "Deny");
    add_rule("192.168.1.101", "192.168.1.201", 54321, 443, "Allow");
    
    int sockfd;
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;
    
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    memset(&client_addr, 0, sizeof(client_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(sockfd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Intrusion Detection System listening on port %d...\n", PORT);
    
    while (1) {
        socklen_t len = sizeof(client_addr);
        int n = recvfrom(sockfd, buffer, MAX_BUFFER_SIZE, MSG_WAITALL, (struct sockaddr *)&client_addr, &len);
        buffer[n] = '\0';

        char *src_ip = inet_ntoa(client_addr.sin_addr);
        int src_port = ntohs(client_addr.sin_port);
        // Assume destination IP and port for testing purposes
        char *dest_ip = "192.168.1.200";
        int dest_port = 80;

        printf("Received packet: %s from %s:%d\n", buffer, src_ip, src_port);
        
        int rule_check = check_rule(src_ip, dest_ip, src_port, dest_port);
        if (rule_check == -1) {
            log_attack(src_ip, dest_ip, src_port, dest_port);
            printf("Packet denied based on rules.\n");
        } else {
            printf("Packet allowed.\n");
        }
    }

    close(sockfd);
    return 0;
}