//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define NUM_RULES 10

struct rule {
    char *pattern;
    int action;
};

int main() {
    struct rule rules[NUM_RULES];
    int i = 0;
    char input[MAX_LENGTH];

    rules[i].pattern = "login";
    rules[i].action = 1;
    i++;

    rules[i].pattern = "password";
    rules[i].action = 2;
    i++;

    rules[i].pattern = "admin";
    rules[i].action = 3;
    i++;

    rules[i].pattern = "root";
    rules[i].action = 4;
    i++;

    rules[i].pattern = "database";
    rules[i].action = 5;
    i++;

    rules[i].pattern = "file";
    rules[i].action = 6;
    i++;

    rules[i].pattern = "server";
    rules[i].action = 7;
    i++;

    rules[i].pattern = "network";
    rules[i].action = 8;
    i++;

    rules[i].pattern = "security";
    rules[i].action = 9;
    i++;

    rules[i].pattern = "attack";
    rules[i].action = 10;
    i++;

    while (1) {
        printf("Enter a string: \n");
        fgets(input, MAX_LENGTH, stdin);
        for (int j = 0; j < NUM_RULES; j++) {
            if (strstr(input, rules[j].pattern)!= NULL) {
                printf("Rule %d triggered: %s\n", rules[j].action, rules[j].pattern);
                break;
            }
        }
    }

    return 0;
}