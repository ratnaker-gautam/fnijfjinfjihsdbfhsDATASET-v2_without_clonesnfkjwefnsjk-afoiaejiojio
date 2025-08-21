//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct resume_t {
    struct word_t words[MAX_WORDS];
    int num_words;
};

void init_word(struct word_t* word) {
    strcpy(word->word, "");
    word->count = 0;
}

void init_resume(struct resume_t* resume) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        init_word(&resume->words[i]);
    }
    resume->num_words = 0;
}

int compare_words(const void* a, const void* b) {
    struct word_t* word1 = (struct word_t*)a;
    struct word_t* word2 = (struct word_t*)b;
    return strcmp(word1->word, word2->word);
}

void add_word(struct resume_t* resume, char* word) {
    int i;
    for (i = 0; i < resume->num_words; i++) {
        if (strcmp(resume->words[i].word, word) == 0) {
            resume->words[i].count++;
            return;
        }
    }
    if (resume->num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    strcpy(resume->words[resume->num_words].word, word);
    resume->words[resume->num_words].count = 1;
    resume->num_words++;
}

void print_resume(struct resume_t* resume) {
    int i;
    qsort(resume->words, resume->num_words, sizeof(struct word_t), compare_words);
    for (i = 0; i < resume->num_words; i++) {
        printf("%s: %d\n", resume->words[i].word, resume->words[i].count);
    }
}

int main() {
    char line[1000];
    struct resume_t resume;
    init_resume(&resume);
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            add_word(&resume, word);
            word = strtok(NULL, ",.?!;:");
        }
    }
    print_resume(&resume);
    return 0;
}