//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 100000
#define MIN_WORD_LENGTH 3

typedef struct {
    char* text;
    int length;
} Sentence;

typedef struct {
    int count;
    Sentence sentences[MAX_SENTENCES];
} Text;

int sentence_compare(const void* a, const void* b) {
    Sentence* sa = (Sentence*)a;
    Sentence* sb = (Sentence*)b;

    return strcmp(sa->text, sb->text);
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    Text text = {0};
    char buffer[MAX_SENTENCE_LENGTH];
    while (fgets(buffer, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        int length = strlen(buffer);
        if (length >= MIN_WORD_LENGTH) {
            Sentence sentence = {buffer, length};
            text.sentences[text.count++] = sentence;
        }
    }

    qsort(text.sentences, text.count, sizeof(Sentence), sentence_compare);

    printf("Summary:\n");
    for (int i = 0; i < text.count; i++) {
        printf("%s\n", text.sentences[i].text);
    }

    fclose(input_file);
    return 0;
}