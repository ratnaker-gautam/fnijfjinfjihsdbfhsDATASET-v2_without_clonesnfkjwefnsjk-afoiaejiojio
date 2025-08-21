//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char *text;
    int length;
};

struct resume {
    struct word *words;
    int num_words;
};

void add_word(struct resume *r, char *text) {
    if (r->num_words >= MAX_WORDS) {
        printf("Error: too many words in resume.\n");
        exit(1);
    }

    struct word *w = malloc(sizeof(struct word));
    w->text = strdup(text);
    w->length = strlen(text);

    r->words[r->num_words++] = *w;
}

int main() {
    FILE *f = fopen("resume.txt", "r");
    if (f == NULL) {
        printf("Error: could not open resume file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    struct resume r = {0};

    while (fgets(line, MAX_WORD_LENGTH, f)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            add_word(&r, token);
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(f);

    printf("Name: %s\n", r.words[0].text);
    printf("Skills:\n");
    for (int i = 1; i < r.num_words; i++) {
        printf("%s\n", r.words[i].text);
    }

    return 0;
}