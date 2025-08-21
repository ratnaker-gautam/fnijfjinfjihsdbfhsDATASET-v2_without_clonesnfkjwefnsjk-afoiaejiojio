//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_RULES 100
#define MAX_NAME_LENGTH 50
#define MAX_IP_LENGTH 16

typedef struct Rule {
    char name[MAX_NAME_LENGTH];
    char ip[MAX_IP_LENGTH];
    int allow; // 1 for allow, 0 for deny
} Rule;

Rule rules[MAX_RULES];
int ruleCount = 0;

void addRule(char *name, char *ip, int allow) {
    if (ruleCount >= MAX_RULES) {
        printf("Uh-oh! We’ve hit the ceiling of our firewall! Can't add more rules, amigo!\n");
        return;
    }
    strcpy(rules[ruleCount].name, name);
    strcpy(rules[ruleCount].ip, ip);
    rules[ruleCount].allow = allow;
    ruleCount++;
    printf("Rule added: %s with IP %s! You're all set, buddy!\n", name, ip);
}

void showRules() {
    printf("Here are the mighty rules guarding our fortress:\n");
    for (int i = 0; i < ruleCount; i++) {
        printf("Rule %d: %s | IP: %s | Action: %s\n", i + 1, rules[i].name, rules[i].ip,
               rules[i].allow ? "ALLOW" : "DENY");
    }
}

void blockTraffic(char *ip) {
    printf("🚫 Blocking traffic from IP: %s 🤖...\n", ip);
    // For simplicity, we just pretend to block here.
}

void allowTraffic(char *ip) {
    printf("😊 Allowing traffic from IP: %s 🎉...\n", ip);
    // For simplicity, we just pretend to allow here.
}

void processTraffic(char *ip) {
    printf("🕵️ Examining traffic from IP: %s...\n", ip);
    for (int i = 0; i < ruleCount; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            if (rules[i].allow) {
                allowTraffic(ip);
                return;
            } else {
                blockTraffic(ip);
                return;
            }
        }
    }
    printf("No specific rule for %s! Might let it through... 😬\n", ip);
}

int main() {
    printf("Welcome to the Fantastic Firewall of Flexington! 🌈\n");

    // Adding some default rules
    addRule("FriendlyBob", "192.168.1.10", 1);
    addRule("SneakyPete", "192.168.1.20", 0);

    char command[10];
    char name[MAX_NAME_LENGTH], ip[MAX_IP_LENGTH];

    while (1) {
        printf("\nWhat would you like to do? (add/show/process/exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            printf("Enter the name of the rule: ");
            scanf("%s", name);
            printf("Enter the IP to be added: ");
            scanf("%s", ip);
            printf("Should I allow (1) or deny (0) this IP? ");
            int allow;
            scanf("%d", &allow);
            addRule(name, ip, allow);

        } else if (strcmp(command, "show") == 0) {
            showRules();

        } else if (strcmp(command, "process") == 0) {
            printf("Enter the IP to process: ");
            scanf("%s", ip);
            processTraffic(ip);

        } else if (strcmp(command, "exit") == 0) {
            printf("⚔️ Exiting the Firewall! Till we meet again! ⚔️\n");
            break;

        } else {
            printf("🤔 Hmm, I don't understand that command. Try again!\n");
        }
    }

    printf("Goodbye, brave warrior! May your packets flow freely!⚡\n");
    return 0;
}