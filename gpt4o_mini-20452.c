//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 10
#define MAX_IP_LEN 16
#define MAX_MSG_LEN 100

typedef struct {
    char ip[MAX_IP_LEN];
    int allow; // 1 for allow, 0 for deny
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *ip, int allow) {
    if (rule_count >= MAX_RULES) {
        printf("Too many rules! This isn't a rule factory, you know!\n");
        return;
    }
    strncpy(rules[rule_count].ip, ip, MAX_IP_LEN - 1);
    rules[rule_count].ip[MAX_IP_LEN - 1] = '\0';  // Null-terminate
    rules[rule_count].allow = allow;
    rule_count++;
    printf("Rule added: %s %s\n", allow ? "ALLOW" : "DENY", ip);
}

int check_ip(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return rules[i].allow;
        }
    }
    // By default, allow if no rules match (let's be friendly!)
    return 1;
}

void log_access(const char *ip, int allowed) {
    if (allowed) {
        printf("🎉 Access granted to %s! Welcome to the party! 🎉\n", ip);
    } else {
        printf("🚫 Access denied to %s. Go home, you're not on the list! 🚫\n", ip);
    }
}

void firewall() {
    char ip[MAX_IP_LEN];
    printf("Welcome to the Bouncer Firewall! ☕\n");

    while (1) {
        printf("Enter an IP address to check (or type 'exit' to leave): ");
        scanf("%s", ip);
        if (strcmp(ip, "exit") == 0) {
            printf("Bouncer has left the building. Goodbye! 🏃\n");
            break;
        }

        int allowed = check_ip(ip);
        log_access(ip, allowed);
    }
}

int main() {
    printf("Initializing the Firewall Bouncer! Let's set some rules! 🎉\n");

    add_rule("192.168.1.1", 1); // Allow
    add_rule("192.168.1.2", 0); // Deny
    add_rule("10.0.0.5", 1);    // Allow
    add_rule("172.16.0.1", 0);   // Deny

    firewall();

    printf("Cleaning up the Firewall... but it was all fun! 🎊\n");
    return 0;
}