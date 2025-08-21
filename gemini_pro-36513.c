//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_WORDS 100

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
} Resume;

int main() {
    // Declare an array of resumes
    Resume resumes[MAX_LINES];

    // Open the resume file
    FILE *fp = fopen("resumes.txt", "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        return EXIT_FAILURE;
    }

    // Read the resumes from the file
    char line[MAX_LINES];
    int line_num = 0;
    while (fgets(line, MAX_LINES, fp) != NULL) {
        // Parse the line into words
        char *words[MAX_WORDS];
        int num_words = 0;
        char *word = strtok(line, " ");
        while (word != NULL) {
            words[num_words++] = strdup(word);
            word = strtok(NULL, " ");
        }

        // Store the words in the resume struct
        resumes[line_num].num_words = num_words;
        for (int i = 0; i < num_words; i++) {
            resumes[line_num].words[i] = words[i];
        }

        line_num++;
    }

    // Close the resume file
    fclose(fp);

    // Print the resumes
    for (int i = 0; i < line_num; i++) {
        printf("Resume %d:\n", i + 1);
        for (int j = 0; j < resumes[i].num_words; j++) {
            printf("%s ", resumes[i].words[j]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}