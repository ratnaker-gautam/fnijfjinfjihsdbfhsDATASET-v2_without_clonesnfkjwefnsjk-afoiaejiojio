//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 20

char *words[MAX_WORDS];
int num_words = 0;

void generate_conspiracy_theory(char *subject) {
    char *verb, *object, *adjective;

    srand(time(NULL));
    int rand_index = rand() % num_words;
    char *rand_word = words[rand_index];

    if (strcmp(rand_word, "government") == 0) {
        verb = "controls";
        object = "our minds";
    } else if (strcmp(rand_word, "aliens") == 0) {
        verb = "are";
        object = "among us";
    } else if (strcmp(rand_word, "chemtrails") == 0) {
        verb = "are poisoning";
        object = "the air we breathe";
    } else {
        verb = "is";
        object = "a lie";
    }

    printf("The %s %s %s %s.\n", subject, verb, object, adjective);
}

int main() {
    FILE *fp;
    char line[MAX_SENTENCE_LENGTH];

    fp = fopen("conspiracy_theories.txt", "r");

    if (fp == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    while (fgets(line, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        char *word = strtok(line, " ");

        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                return 1;
            }

            words[num_words] = word;
            num_words++;

            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    char subject[MAX_SENTENCE_LENGTH];
    printf("Enter a subject: ");
    fgets(subject, MAX_SENTENCE_LENGTH, stdin);

    generate_conspiracy_theory(subject);

    return 0;
}