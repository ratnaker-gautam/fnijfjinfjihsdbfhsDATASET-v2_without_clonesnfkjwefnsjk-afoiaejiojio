//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 20
#define MAX_NUM_SENTENCES 10
#define MAX_NUM_STORIES 5

struct sentence {
    char words[MAX_SENTENCE_LENGTH];
    int length;
};

struct story {
    struct sentence sentences[MAX_NUM_SENTENCES];
    int num_sentences;
    int num_words;
};

struct story generate_story(int num_sentences) {
    struct story story;
    story.num_sentences = num_sentences;
    story.num_words = 0;

    for (int i = 0; i < num_sentences; i++) {
        struct sentence sentence;
        sentence.length = rand() % MAX_SENTENCE_LENGTH + 1;

        for (int j = 0; j < sentence.length; j++) {
            char c = rand() % 26 + 'a';
            sentence.words[j] = toupper(c);
        }

        strcat(story.sentences[i].words, " ");
        for (int j = 0; j < sentence.length; j++) {
            strcat(story.sentences[i].words, sentence.words[j]);
        }
        strcat(story.sentences[i].words, ". ");

        story.num_words += sentence.length;
    }

    return story;
}

void print_story(struct story story) {
    for (int i = 0; i < story.num_sentences; i++) {
        printf("%s\n", story.sentences[i].words);
    }
}

int main() {
    srand(time(NULL));

    struct story story1 = generate_story(5);
    struct story story2 = generate_story(3);
    struct story story3 = generate_story(7);
    struct story story4 = generate_story(4);
    struct story story5 = generate_story(2);

    printf("Story 1:\n");
    print_story(story1);

    printf("\n\nStory 2:\n");
    print_story(story2);

    printf("\n\nStory 3:\n");
    print_story(story3);

    printf("\n\nStory 4:\n");
    print_story(story4);

    printf("\n\nStory 5:\n");
    print_story(story5);

    return 0;
}