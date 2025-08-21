//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256

void detect_mystery(const char *line, int *mystery_count) {
    const char *mystery_keywords[] = { "murder", "detective", "crime", "clue", "suspicion", "evidence", "mystery", "case" };
    int keywords_count = sizeof(mystery_keywords) / sizeof(mystery_keywords[0]);
    
    for (int i = 0; i < keywords_count; i++) {
        if (strstr(line, mystery_keywords[i]) != NULL) {
            (*mystery_count)++;
            break; // Count this line once if it contains any mystery keyword
        }
    }
}

void analyze_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }
    
    int line_count = 0;
    int mystery_count = 0;

    while (fgets(line, sizeof(line), file)) {
        line_count++;
        detect_mystery(line, &mystery_count);
    }

    fclose(file);

    printf("Total lines analyzed: %d\n", line_count);
    printf("Lines containing mystery keywords: %d\n", mystery_count);
}

void display_summary(const char *filename) {
    printf("\n--- Mystery Analysis of %s ---\n\n", filename);
    analyze_text(filename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    display_summary(argv[1]);

    return EXIT_SUCCESS;
}