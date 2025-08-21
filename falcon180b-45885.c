//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word {
    char *word;
    int frequency;
};

struct resume {
    int num_words;
    struct word *words;
};

void read_file(FILE *file, struct resume *resume) {
    char line[MAX_LINE_LENGTH];
    char *token;
    struct word *word_ptr;

    resume->num_words = 0;
    resume->words = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, " \n\t\r");
        while (token!= NULL) {
            if (resume->num_words == MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            word_ptr = (struct word *) malloc(sizeof(struct word));
            word_ptr->word = strdup(token);
            word_ptr->frequency = 1;
            resume->words = (struct word *) realloc(resume->words, sizeof(struct word) * ++resume->num_words);
            resume->words[resume->num_words - 1] = *word_ptr;

            token = strtok(NULL, " \n\t\r");
        }
    }

    if (resume->num_words == 0) {
        printf("Error: Empty resume.\n");
        exit(1);
    }
}

void print_resume(const struct resume *resume) {
    int i;

    printf("Resume:\n");
    for (i = 0; i < resume->num_words; i++) {
        printf("%s: %d\n", resume->words[i].word, resume->words[i].frequency);
    }
}

void free_resume(struct resume *resume) {
    int i;

    for (i = 0; i < resume->num_words; i++) {
        free(resume->words[i].word);
    }

    free(resume->words);
    resume->words = NULL;
    resume->num_words = 0;
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct resume resume;

    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_file(file, &resume);
    print_resume(&resume);
    free_resume(&resume);

    fclose(file);
    return 0;
}