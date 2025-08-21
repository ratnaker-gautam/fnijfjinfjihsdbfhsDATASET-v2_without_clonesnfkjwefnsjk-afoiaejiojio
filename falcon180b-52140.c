//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 30

struct Word {
    char word[MAX_WORD_LEN];
    int frequency;
};

struct Resume {
    int numWords;
    struct Word words[MAX_WORDS];
};

void readResume(FILE *fp, struct Resume *resume) {
    char line[MAX_WORD_LEN];
    char *word;
    int i;
    int numWords = 0;

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, " \t\n\r");
        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, resume->words[i].word) == 0) {
                    resume->words[i].frequency++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(resume->words[numWords].word, word);
                resume->words[numWords].frequency = 1;
                numWords++;
                if (numWords == MAX_WORDS) {
                    break;
                }
            }
            word = strtok(NULL, " \t\n\r");
        }
    }
    resume->numWords = numWords;
}

void printResume(struct Resume *resume) {
    int i;

    for (i = 0; i < resume->numWords; i++) {
        printf("%s %d\n", resume->words[i].word, resume->words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    struct Resume resume;

    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    readResume(fp, &resume);
    fclose(fp);

    printResume(&resume);

    return 0;
}