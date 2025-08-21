//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 100000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} Word;

Word words[MAX_WORDS];
int num_words;

void init() {
    num_words = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].freq = 0;
    }
}

void load_words(char *filename) {
    FILE *fp;
    char line[1024];
    char word[MAX_WORD_LEN];
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int len = strlen(line);
        char *p = line;
        while ((p = strtok(p, " \t\r\n"))!= NULL) {
            len = strlen(p);
            if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
                strcpy(word, p);
                for (int i = 0; i < strlen(word); i++) {
                    word[i] = tolower(word[i]);
                }
                int found = 0;
                for (int i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].freq++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[num_words].word, word);
                    words[num_words].freq = 1;
                    num_words++;
                }
            }
        }
    }
    fclose(fp);
}

int is_spam(char *email) {
    int spam_score = 0;
    char *p = email;
    while ((p = strtok(p, " \t\r\n"))!= NULL) {
        if (strlen(p) > MAX_WORD_LEN) {
            spam_score += 2;
        } else {
            for (int i = 0; i < num_words; i++) {
                if (strcmp(p, words[i].word) == 0) {
                    spam_score += words[i].freq;
                    break;
                }
            }
        }
    }
    if (spam_score > 5) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    init();
    load_words("words.txt");
    char email[1024];
    while (fgets(email, sizeof(email), stdin)!= NULL) {
        int is_spam_email = is_spam(email);
        if (is_spam_email) {
            printf("Spam\n");
        } else {
            printf("Not Spam\n");
        }
    }
    return 0;
}