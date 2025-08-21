//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_LINE 1024
#define MAX_WORD_LEN 64
#define MAX_WORD_COUNT 1000
#define MAX_IP_COUNT 10000

typedef struct {
    char ip[16];
    int count;
} IPCount;

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void add_ip(IPCount *ip_counts, int count, char *ip) {
    for (int i = 0; i < ip_counts->count; i++) {
        if (strcmp(ip_counts->ip, ip) == 0) {
            ip_counts->count += count;
            return;
        }
    }
    strcpy(ip_counts->ip, ip);
    ip_counts->count = count;
    ip_counts->count++;
}

void add_word(WordCount *word_counts, int count, char *word) {
    for (int i = 0; i < word_counts->count; i++) {
        if (strcmp(word_counts->word, word) == 0) {
            word_counts->count += count;
            return;
        }
    }
    strcpy(word_counts->word, word);
    word_counts->count = count;
    word_counts->count++;
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE *logfile = fopen(argv[1], "r");
    if (logfile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    IPCount ip_counts[MAX_IP_COUNT];
    memset(ip_counts, 0, sizeof(ip_counts));

    WordCount word_counts[MAX_WORD_COUNT];
    memset(word_counts, 0, sizeof(word_counts));

    char log_line[MAX_LOG_LINE];
    while (fgets(log_line, MAX_LOG_LINE, logfile)!= NULL) {
        char *token = strtok(log_line, " ");
        while (token!= NULL) {
            if (isdigit(token[0])) {
                add_ip(ip_counts, atoi(token), token);
            } else if (isalpha(token[0])) {
                add_word(word_counts, 1, token);
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(logfile);

    printf("IP Address Counts:\n");
    for (int i = 0; i < ip_counts->count; i++) {
        printf("%s: %d\n", ip_counts[i].ip, ip_counts[i].count);
    }

    printf("\nWord Counts:\n");
    for (int i = 0; i < word_counts->count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}