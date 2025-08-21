//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 32
#define MAX_RULES 100

typedef struct {
    char *word;
    int action;
} Rule;

typedef struct {
    Rule rules[MAX_RULES];
    int numRules;
} Firewall;

void initFirewall(Firewall *fw) {
    fw->numRules = 0;
}

void addRule(Firewall *fw, char *word, int action) {
    if (fw->numRules >= MAX_RULES) {
        printf("Error: Maximum number of rules exceeded.\n");
        return;
    }

    fw->rules[fw->numRules].word = strdup(word);
    fw->rules[fw->numRules].action = action;
    fw->numRules++;
}

int matchRule(Firewall *fw, char *line) {
    char *word;
    int action;

    for (int i = 0; i < fw->numRules; i++) {
        word = fw->rules[i].word;
        action = fw->rules[i].action;

        if (strcasecmp(word, line) == 0) {
            return action;
        }
    }

    return 0;
}

int main() {
    Firewall fw;
    initFirewall(&fw);

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        int action = matchRule(&fw, line);
        if (action == 0) {
            printf("Action: Block\n");
        } else {
            printf("Action: Allow\n");
        }
    }

    return 0;
}