//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PATTERNS 10
#define MAX_PATTERN_LEN 100
#define MAX_LOG_ENTRIES 100

typedef struct {
    char *pattern;
    int pattern_len;
    int count;
} pattern_t;

pattern_t patterns[MAX_PATTERNS];
int num_patterns = 0;

void add_pattern(char *pattern) {
    if (num_patterns >= MAX_PATTERNS) {
        printf("Error: Too many patterns.\n");
        return;
    }

    patterns[num_patterns].pattern = strdup(pattern);
    patterns[num_patterns].pattern_len = strlen(pattern);
    patterns[num_patterns].count = 0;

    num_patterns++;
}

void log_entry(char *entry) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    printf("[%d-%02d-%02d %02d:%02d:%02d] %s\n", tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday, tm->tm_hour, tm->tm_min, tm->tm_sec, entry);
}

int main() {
    char input[1024];
    char *token;

    add_pattern("ERROR");
    add_pattern("WARNING");

    while (fgets(input, sizeof(input), stdin)) {
        token = strtok(input, " ");

        while (token!= NULL) {
            int i;

            for (i = 0; i < num_patterns; i++) {
                if (strcasecmp(token, patterns[i].pattern) == 0) {
                    patterns[i].count++;
                    log_entry(input);
                    break;
                }
            }

            token = strtok(NULL, " ");
        }
    }

    return 0;
}