//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <stdbool.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define FIREWALL_RULES 10

typedef struct FirewallRule {
    char ipAddress[16];
    bool allow; // True for allow, false for deny
} FirewallRule;

FirewallRule rules[FIREWALL_RULES];
int ruleCount = 0;

void addRule(const char *ipAddress, bool allow) {
    if (ruleCount < FIREWALL_RULES) {
        strncpy(rules[ruleCount].ipAddress, ipAddress, 15);
        rules[ruleCount].ipAddress[15] = '\0';
        rules[ruleCount].allow = allow;
        ruleCount++;
    } else {
        printf("Rule limit reached. Can't add more rules.\n");
    }
}

bool checkAccess(const char *ipAddress) {
    for (int i = 0; i < ruleCount; i++) {
        if (strcmp(rules[i].ipAddress, ipAddress) == 0) {
            return rules[i].allow;
        }
    }
    return false; // Default deny if not found
}

void printRules() {
    printf("Current Firewall Rules:\n");
    for (int i = 0; i < ruleCount; i++) {
        printf("%s: %s\n", rules[i].ipAddress, rules[i].allow ? "ALLOW" : "DENY");
    }
}

void initializeFirewall() {
    addRule("192.168.1.1", true);
    addRule("192.168.1.100", false);
    addRule("10.0.0.5", true);
    addRule("172.16.0.1", true);
    addRule("203.0.113.1", false);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char ipAddress[16];
    
    initializeFirewall();
    printRules();

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Firewall Listening on port %d...\n", PORT);
    
    while (true) {
        // Accepting incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        // Convert IP from binary to text form
        inet_ntop(AF_INET, &address.sin_addr, ipAddress, sizeof(ipAddress));
        printf("Connection attempt from %s\n", ipAddress);

        // Check if IP is allowed or denied
        if (checkAccess(ipAddress)) {
            printf("Access granted to %s\n", ipAddress);
            send(new_socket, "Welcome to the server!\n", 24, 0);
        } else {
            printf("Access denied to %s\n", ipAddress);
            send(new_socket, "Access Denied!\n", 16, 0);
            close(new_socket);
            continue;
        }

        // Reading client message
        ssize_t bytesRead = read(new_socket, buffer, BUFFER_SIZE);
        if (bytesRead > 0) {
            printf("Message from %s: %s\n", ipAddress, buffer);
        }

        // Close the socket
        close(new_socket);
    }

    return 0;
}