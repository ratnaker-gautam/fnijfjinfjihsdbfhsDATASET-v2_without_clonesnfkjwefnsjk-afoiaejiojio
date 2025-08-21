//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEYWORDS 3

typedef struct {
    char keyword[25];
    int count;
} Keyword;

void initialize_keywords(Keyword keywords[]) {
    strcpy(keywords[0].keyword, "failed");
    keywords[0].count = 0;

    strcpy(keywords[1].keyword, "unauthorized");
    keywords[1].count = 0;

    strcpy(keywords[2].keyword, "access denied");
    keywords[2].count = 0;
}

void analyze_log(const char *filename, Keyword keywords[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < MAX_KEYWORDS; i++) {
            if (strstr(line, keywords[i].keyword) != NULL) {
                keywords[i].count++;
            }
        }
    }

    fclose(file);
}

void display_results(Keyword keywords[]) {
    printf("Intrusion Detection Summary:\n");
    printf("---------------------------------\n");
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        printf("Keyword: '%s' | Count: %d\n", keywords[i].keyword, keywords[i].count);
    }
    printf("---------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Keyword keywords[MAX_KEYWORDS];
    initialize_keywords(keywords);
    analyze_log(argv[1], keywords);
    display_results(keywords);

    return EXIT_SUCCESS;
}