//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_RULES 100
#define MAX_IP_LEN 16
#define PORT_NUM 8080
#define BUFFER_SIZE 1024

typedef struct {
    char ip[MAX_IP_LEN]; // IP address we want to filter
    int action; // 0: Allow, 1: Block
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void add_rule(const char *ip, int action) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip, ip, MAX_IP_LEN);
        rules[rule_count].action = action;
        rule_count++;
        printf("Rule added: %s - %s\n", ip, action ? "Block" : "Allow");
    } else {
        printf("Maximum rule limit reached!\n");
    }
}

int is_blocked(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return rules[i].action;
        }
    }
    return 0; // Default is allow
}

void log_action(const char *ip, const char *action) {
    FILE *log_file = fopen("firewall.log", "a");
    if (log_file != NULL) {
        fprintf(log_file, "Access %s from IP: %s\n", action, ip);
        fclose(log_file);
    } else {
        fprintf(stderr, "Could not open log file: %s\n", strerror(errno));
    }
}

void setup_server() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT_NUM);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Bind failed");
    }

    if (listen(sockfd, 5) < 0) {
        handle_error("Listen failed");
    }

    printf("Firewall server running on port %d\n", PORT_NUM);

    while (1) {
        int new_sock = accept(sockfd, (struct sockaddr *)&client_addr, &addr_len);
        if (new_sock < 0) {
            handle_error("Accept failed");
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

        if (is_blocked(client_ip)) {
            printf("Blocked access for IP: %s\n", client_ip);
            log_action(client_ip, "Blocked");
            close(new_sock);
            continue; // Move to the next client without processing
        }

        printf("Allowed access for IP: %s\n", client_ip);
        log_action(client_ip, "Allowed");

        char buffer[BUFFER_SIZE] = {0};
        int bytes_read = read(new_sock, buffer, sizeof(buffer));
        if (bytes_read > 0) {
            printf("Received from %s: %s\n", client_ip, buffer);
            write(new_sock, buffer, bytes_read); // Echo back
        }

        close(new_sock);
    }

    close(sockfd);
}

int main() {
    // Add some sample rules for IP filtering
    add_rule("192.168.1.10", 1); // Block this IP
    add_rule("10.0.0.2", 0);     // Allow this IP
    add_rule("172.16.0.5", 1);   // Block this IP

    // Setup and run the server
    setup_server();

    return 0;
}