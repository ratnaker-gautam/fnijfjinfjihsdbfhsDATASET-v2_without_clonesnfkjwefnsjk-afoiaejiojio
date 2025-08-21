//Falcon-180B DATASET v1.0 Category: Firewall ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80

struct rule {
    char source_ip[16];
    char dest_ip[16];
    char action;
};

int read_rules(struct rule rules[]) {
    FILE *file;
    char line[MAX_RULE_LENGTH];
    int count = 0;

    file = fopen("firewall_rules.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open firewall rules file.\n");
        return -1;
    }

    while (fgets(line, MAX_RULE_LENGTH, file)!= NULL) {
        if (count >= MAX_RULES) {
            printf("Error: Maximum number of rules exceeded.\n");
            fclose(file);
            return -1;
        }

        if (sscanf(line, "%15s %15s %c", rules[count].source_ip, rules[count].dest_ip, &rules[count].action)!= 3) {
            printf("Error: Invalid rule format.\n");
            fclose(file);
            return -1;
        }

        count++;
    }

    fclose(file);
    return count;
}

int main() {
    struct rule rules[MAX_RULES];
    int num_rules;

    num_rules = read_rules(rules);
    if (num_rules <= 0) {
        return 1;
    }

    char source_ip[16];
    char dest_ip[16];

    printf("Enter source IP address: ");
    scanf("%15s", source_ip);

    printf("Enter destination IP address: ");
    scanf("%15s", dest_ip);

    int i;
    for (i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].source_ip, source_ip) == 0 && strcmp(rules[i].dest_ip, dest_ip) == 0) {
            switch (rules[i].action) {
                case 'A':
                    printf("Access granted.\n");
                    break;
                case 'D':
                    printf("Access denied.\n");
                    break;
                default:
                    printf("Error: Invalid action.\n");
            }

            return 0;
        }
    }

    printf("Access denied.\n");

    return 0;
}