//Falcon-180B DATASET v1.0 Category: Firewall ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80

typedef struct {
    char rule[MAX_RULE_LENGTH];
    int action;
} Rule;

int main(int argc, char *argv[]) {
    int num_rules = 0;
    Rule rules[MAX_RULES];

    // Read rules from configuration file
    FILE *config_file = fopen("firewall_config.txt", "r");
    if (config_file == NULL) {
        printf("Error: Could not open configuration file.\n");
        return 1;
    }

    char line[MAX_RULE_LENGTH];
    while (fgets(line, MAX_RULE_LENGTH, config_file)!= NULL) {
        if (num_rules >= MAX_RULES) {
            printf("Error: Too many rules defined.\n");
            return 1;
        }

        strcpy(rules[num_rules].rule, line);
        rules[num_rules].action = 0; // Default action is allow

        num_rules++;
    }

    fclose(config_file);

    // Process incoming traffic
    while (1) {
        char packet[MAX_RULE_LENGTH];
        fgets(packet, MAX_RULE_LENGTH, stdin);

        int match_found = 0;
        for (int i = 0; i < num_rules; i++) {
            if (strstr(packet, rules[i].rule)!= NULL) {
                match_found = 1;
                if (rules[i].action == 0) {
                    printf("Packet allowed: %s\n", packet);
                } else {
                    printf("Packet denied: %s\n", packet);
                }
                break;
            }
        }

        if (!match_found) {
            printf("Packet dropped: %s\n", packet);
        }
    }

    return 0;
}