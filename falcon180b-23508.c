//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 20
#define MAX_SENTENCE_LENGTH 80

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
} Sentence;

typedef struct {
    Sentence *sentences;
    int num_sentences;
} Text;

void read_sentences(Text *text) {
    FILE *file = fopen("gps_navigation.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        exit(1);
    }

    char line[MAX_SENTENCE_LENGTH];
    Sentence sentence;
    memset(&sentence, 0, sizeof(Sentence));

    while (fgets(line, MAX_SENTENCE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (sentence.num_words >= MAX_WORDS) {
                printf("Error: sentence too long\n");
                exit(1);
            }
            sentence.words[sentence.num_words++] = word;
            word = strtok(NULL, " ");
        }
        if (sentence.num_words > 0) {
            text->sentences = realloc(text->sentences, sizeof(Sentence) * (text->num_sentences + 1));
            text->sentences[text->num_sentences++] = sentence;
            memset(&sentence, 0, sizeof(Sentence));
        }
    }

    fclose(file);
}

void speak_sentence(const Sentence *sentence) {
    for (int i = 0; i < sentence->num_words; i++) {
        printf("%s ", sentence->words[i]);
    }
    printf("\n");
}

int main() {
    Text text;
    read_sentences(&text);

    int current_sentence = 0;
    while (current_sentence < text.num_sentences) {
        speak_sentence(&text.sentences[current_sentence]);
        current_sentence++;
    }

    return 0;
}