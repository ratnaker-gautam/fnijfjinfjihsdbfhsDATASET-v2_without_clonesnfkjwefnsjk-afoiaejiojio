//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

typedef struct {
    char* pattern;
    int pattern_size;
    char* replacement;
    int replacement_size;
} rule;

void* apply_rules(void* arg) {
    char* input = (char*) arg;
    char* output = malloc(MAX_SIZE);
    memset(output, 0, MAX_SIZE);

    rule* rules = (rule*) malloc(sizeof(rule) * 2);

    rules[0].pattern = "happy";
    rules[0].pattern_size = strlen(rules[0].pattern);
    rules[0].replacement = "joyful";
    rules[0].replacement_size = strlen(rules[0].replacement);

    rules[1].pattern = "sad";
    rules[1].pattern_size = strlen(rules[1].pattern);
    rules[1].replacement = "cheerful";
    rules[1].replacement_size = strlen(rules[1].replacement);

    char* temp = input;
    while (*temp!= '\0') {
        int i;
        for (i = 0; i < 2; i++) {
            if (strncmp(temp, rules[i].pattern, rules[i].pattern_size) == 0) {
                strncat(output, rules[i].replacement, rules[i].replacement_size);
                temp += rules[i].pattern_size;
                break;
            }
        }
        if (i == 2) {
            strncat(output, temp, 1);
            temp++;
        }
    }

    printf("Original input: %s\n", input);
    printf("Modified output: %s\n", output);

    free(input);
    free(output);
    free(rules);

    return NULL;
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, apply_rules, "I am happy to be a programmer! ");
    pthread_join(thread_id, NULL);

    return 0;
}