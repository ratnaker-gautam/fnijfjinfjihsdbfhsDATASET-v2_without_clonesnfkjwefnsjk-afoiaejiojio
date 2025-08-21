//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_LINE_LENGTH 256
#define MAX_KEYWORD_LENGTH 30

typedef struct {
    char name[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

void analyze_file(const char *filename, Keyword *keywords, int *num_keywords);
void print_summary(Keyword *keywords, int num_keywords);

int main() {
    char *filenames[MAX_FILES] = {
        "case1.txt",
        "case2.txt",
        "case3.txt"
    };

    Keyword keywords[MAX_LINE_LENGTH];
    int num_keywords = 0;

    for (int i = 0; i < 3; i++) {
        printf("Analyzing case file: %s\n", filenames[i]);
        analyze_file(filenames[i], keywords, &num_keywords);
    }

    print_summary(keywords, num_keywords);
    
    return 0;
}

void analyze_file(const char *filename, Keyword *keywords, int *num_keywords) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    const char *search_terms[] = { "murder", "theft", "suspect", "alibi", "evidence", "victim", "detective", "clue" };
    int search_count = sizeof(search_terms) / sizeof(search_terms[0]);

    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < search_count; i++) {
            if (strstr(line, search_terms[i]) != NULL) {
                // Check if keyword already exists
                int found = 0;
                for (int j = 0; j < *num_keywords; j++) {
                    if (strcmp(keywords[j].name, search_terms[i]) == 0) {
                        keywords[j].count++;
                        found = 1;
                        break;
                    }
                }
                // If keyword not found, add new one
                if (!found) {
                    strcpy(keywords[*num_keywords].name, search_terms[i]);
                    keywords[*num_keywords].count = 1;
                    (*num_keywords)++;
                }
            }
        }
    }

    fclose(file);
}

void print_summary(Keyword *keywords, int num_keywords) {
    printf("\n--- Summary of Findings ---\n");
    for (int i = 0; i < num_keywords; i++) {
        printf("Keyword: %-10s \t Count: %d\n", keywords[i].name, keywords[i].count);
    }
    printf("---------------------------\n");
}