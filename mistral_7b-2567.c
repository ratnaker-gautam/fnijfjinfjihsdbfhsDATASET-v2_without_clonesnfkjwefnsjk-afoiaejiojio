//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 4096
#define MAX_WORDS_PER_LINE 128
#define MAX_IP_LENGTH 16
#define HASH_TABLE_SIZE 1000003

typedef struct {
    char ip[MAX_IP_LENGTH];
    int count;
} ip_count;

unsigned long hash(char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % HASH_TABLE_SIZE;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *word, *ip;
    int word_count = 0;
    int ip_count_index;
    ip_count *ip_count_table = calloc(HASH_TABLE_SIZE, sizeof(ip_count));

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        word_count = 0;
        word = strtok(line, " ");

        while (word != NULL) {
            if (strlen(word) >= MAX_IP_LENGTH) {
                ip = word;
                for (int i = 0; i < MAX_IP_LENGTH && isdigit(ip[i]); i++) {
                    ip[i] = tolower(ip[i]);
                }

                ip_count_index = hash(ip);
                ip_count_table[ip_count_index].count++;
            }

            word = strtok(NULL, " ");
            word_count++;
        }
    }

    fclose(file);

    printf("IP addresses and their occurrences:\n");
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (ip_count_table[i].count > 0) {
            printf("%s: %d\n", ip_count_table[i].ip, ip_count_table[i].count);
        }
    }

    free(ip_count_table);

    return 0;
}