//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define SIZE 1000000 //Maximum number of words
#define THRESHOLD 0.5 //Spam threshold

struct word_count {
    char word[20];
    int count;
};

int compare(const void *a, const void *b) {
    struct word_count *p1 = (struct word_count *)a;
    struct word_count *p2 = (struct word_count *)b;
    return strcmp(p1->word, p2->word);
}

int main() {
    FILE *fp;
    char line[1000];
    char *word;
    struct word_count words[SIZE];
    int i, j, k;
    int num_words = 0;
    int num_spam = 0;
    double spam_count = 0.0;

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " \n\r\t");
        while (word!= NULL) {
            if (num_words >= SIZE) {
                printf("Maximum number of words exceeded\n");
                exit(1);
            }
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
            word = strtok(NULL, " \n\r\t");
        }
    }

    fclose(fp);

    qsort(words, num_words, sizeof(struct word_count), compare);

    fp = fopen("email.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " \n\r\t");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= SIZE) {
                    printf("Maximum number of words exceeded\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
                break;
            }
            word = strtok(NULL, " \n\r\t");
        }
    }

    fclose(fp);

    for (i = 0; i < num_words; i++) {
        spam_count += pow(words[i].count, 2.0);
    }

    for (i = 0; i < num_words; i++) {
        if (words[i].count > THRESHOLD * num_words) {
            num_spam++;
        }
    }

    if (num_spam > 0) {
        printf("Spam detected\n");
    } else {
        printf("No spam detected\n");
    }

    printf("Total number of words: %d\n", num_words);
    printf("Number of spam words: %d\n", num_spam);
    printf("Spam count: %.2f\n", spam_count);

    return 0;
}