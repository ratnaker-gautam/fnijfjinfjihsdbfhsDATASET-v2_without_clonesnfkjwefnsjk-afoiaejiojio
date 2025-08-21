//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERNS 10
#define MAX_PATTERN_LEN 100
#define MAX_LOG_ENTRIES 100

typedef struct {
    char pattern[MAX_PATTERN_LEN];
    int is_valid;
} pattern_t;

pattern_t patterns[MAX_PATTERNS];
int num_patterns = 0;

void add_pattern(char *pattern) {
    if (num_patterns >= MAX_PATTERNS) {
        printf("Error: Maximum number of patterns reached.\n");
        exit(1);
    }

    strncpy(patterns[num_patterns].pattern, pattern, MAX_PATTERN_LEN);
    patterns[num_patterns].is_valid = 1;
    num_patterns++;
}

int match_pattern(char *log_entry, pattern_t *pattern) {
    int i = 0;
    while (i < strlen(log_entry) && i < strlen(pattern->pattern)) {
        if (log_entry[i]!= pattern->pattern[i]) {
            return 0;
        }
        i++;
    }

    if (i == strlen(pattern->pattern)) {
        return 1;
    } else {
        return 0;
    }
}

void analyze_log_entry(char *log_entry) {
    int i;

    for (i = 0; i < num_patterns; i++) {
        if (match_pattern(log_entry, &patterns[i])) {
            printf("Potential intrusion detected: %s\n", patterns[i].pattern);
        }
    }
}

int main() {
    // Add patterns
    add_pattern("admin login");
    add_pattern("root login");

    // Analyze log entries
    analyze_log_entry("admin login from 192.168.0.1");
    analyze_log_entry("root login from 192.168.0.2");

    return 0;
}