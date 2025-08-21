//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_STRING_LENGTH 256

typedef enum {
    ALLOW,
    BLOCK
} RuleType;

typedef struct {
    RuleType type;
    char pattern[MAX_STRING_LENGTH];
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void load_rules(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open rules file");
        exit(EXIT_FAILURE);
    }
    
    char buffer[MAX_STRING_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        Rule rule;
        if (strncmp(buffer, "ALLOW ", 6) == 0) {
            rule.type = ALLOW;
            strcpy(rule.pattern, buffer + 6);
        } else if (strncmp(buffer, "BLOCK ", 6) == 0) {
            rule.type = BLOCK;
            strcpy(rule.pattern, buffer + 6);
        } else {
            fprintf(stderr, "Invalid rule format: %s", buffer);
            continue;
        }
        
        // Remove newline character from pattern
        rule.pattern[strcspn(rule.pattern, "\n")] = '\0';
        rules[rule_count++] = rule;
    }
    
    fclose(file);
}

void check_packet(const char *packet) {
    for (int i = 0; i < rule_count; i++) {
        Rule rule = rules[i];
        if (strstr(packet, rule.pattern) != NULL) {
            if (rule.type == BLOCK) {
                printf("Packet blocked: %s\n", packet);
                return;
            } else if (rule.type == ALLOW) {
                printf("Packet allowed: %s\n", packet);
                return;
            }
        }
    }
    printf("Packet allowed by default: %s\n", packet);
}

void cleanup_rules() {
    rule_count = 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <rules_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    load_rules(argv[1]);
    
    char packet[MAX_STRING_LENGTH];
    while (1) {
        printf("Enter packet string (or 'exit' to quit): ");
        fgets(packet, sizeof(packet), stdin);
        
        if (strncmp(packet, "exit", 4) == 0) {
            break;
        }
        
        // Remove the newline character
        packet[strcspn(packet, "\n")] = '\0';
        check_packet(packet);
    }
    
    cleanup_rules();
    return 0;
}