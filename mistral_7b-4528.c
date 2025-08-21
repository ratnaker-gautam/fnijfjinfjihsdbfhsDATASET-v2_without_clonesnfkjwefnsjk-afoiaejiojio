//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 256
#define LOG_FILE "logs.txt"
typedef struct {
    char token[MAX_TOKENS];
    int count;
} token_count;
token_count token_stats[128];
void process_log_line(char line[]) {
    char token[MAX_TOKENS];
    char *token_ptr;
    int token_index;
    int status_code;
    for (token_index = 0; token_index < 128; token_index++) {
        memset(token_stats[token_index].token, 0, MAX_TOKENS);
        token_stats[token_index].count = 0;
    }
    token_ptr = strtok(line, " ");
    while (token_ptr != NULL) {
        strcpy(token, token_ptr);
        for (token_index = 0; token_index < 128; token_index++) {
            if (strcmp(token_stats[token_index].token, token) == 0) {
                token_stats[token_index].count++;
                break;
            }
        }
        if (token_index == 128) {
            strcpy(token_stats[0].token, token);
            token_stats[0].count++;
        }
        token_ptr = strtok(NULL, " ");
    }
    sscanf(token_stats[1].token, "%d", &status_code);
    token_stats[status_code].count++;
}
int main() {
    FILE *log_file;
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        fprintf(stderr, "Could not open log file %s\n", LOG_FILE);
        exit(1);
    }
    while (fgets(line, MAX_LINE_LENGTH, log_file) != NULL) {
        process_log_line(line);
        line_count++;
    }
    fclose(log_file);
    printf("Log analysis complete. Processed %d lines.\n", line_count);
    printf("\nToken\t\tCount\n");
    for (int i = 0; i < 128; i++) {
        if (token_stats[i].count > 0) {
            printf("%s\t\t%d\n", token_stats[i].token, token_stats[i].count);
        }
    }
    printf("\nStatus Code\tCount\n");
    for (int i = 0; i < 128; i++) {
        if (isdigit(token_stats[i].token[0])) {
            printf("%s\t\t%d\n", token_stats[i].token, token_stats[i].count);
        }
    }
    return 0;
}