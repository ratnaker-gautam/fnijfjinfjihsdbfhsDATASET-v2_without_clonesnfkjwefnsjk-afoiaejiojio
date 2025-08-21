//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: futuristic
// Cybernetic Word Navigator (CWN) 2042: A Linguistic Cartographer

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants and Definitions
#define MAX_TERMS 10000
#define DELIMITERS " ,.;:\"!()[]{}"

// Structures
typedef struct {
    char *term;
    int count;
} TermCount;

// Function Prototypes
TermCount *initTermCount(const char *term);
void freeTermCount(TermCount *tc);
TermCount *findTermCount(const char *term, TermCount *terms, int numTerms);
int compareTermCounts(const void *tc1, const void *tc2);

// Main Function
int main() {
    // Initialize Variables
    char text[100000];
    TermCount terms[MAX_TERMS];
    int numTerms = 0;

    // Read Text Input
    printf("Enter text to analyze (max 100,000 chars):\n");
    fgets(text, sizeof(text), stdin);

    // Tokenize and Count Words
    char *nextToken = strtok(text, DELIMITERS);
    while (nextToken != NULL) {
        TermCount *tc = findTermCount(nextToken, terms, numTerms);
        if (tc == NULL) {
            tc = initTermCount(nextToken);
            terms[numTerms++] = *tc;
        }
        tc->count++;
        nextToken = strtok(NULL, DELIMITERS);
    }

    // Sort Term Counts
    qsort(terms, numTerms, sizeof(TermCount), compareTermCounts);

    // Display Term Counts
    printf("\nWord Frequency Analysis:\n");
    for (int i = 0; i < numTerms; i++) {
        TermCount tc = terms[i];
        printf("%16s: %d\n", tc.term, tc.count);
    }

    // Cleanup
    for (int i = 0; i < numTerms; i++) {
        freeTermCount(&terms[i]);
    }

    return 0;
}

// Initialize TermCount
TermCount *initTermCount(const char *term) {
    TermCount *tc = malloc(sizeof(TermCount));
    tc->term = malloc(strlen(term) + 1);
    strcpy(tc->term, term);
    tc->count = 0;
    return tc;
}

// Free TermCount
void freeTermCount(TermCount *tc) {
    free(tc->term);
    free(tc);
}

// Find TermCount
TermCount *findTermCount(const char *term, TermCount *terms, int numTerms) {
    for (int i = 0; i < numTerms; i++) {
        if (strcmp(term, terms[i].term) == 0) {
            return &terms[i];
        }
    }
    return NULL;
}

// Compare TermCounts
int compareTermCounts(const void *tc1, const void *tc2) {
    TermCount *t1 = (TermCount *)tc1;
    TermCount *t2 = (TermCount *)tc2;
    return t2->count - t1->count;
}