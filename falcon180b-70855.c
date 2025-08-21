//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 500
#define MAX_LENGTH 20
#define MAX_SENTENCES 10

typedef struct {
    char *words[MAX_SENTENCES];
    int lengths[MAX_SENTENCES];
} Sentence;

char *nouns[] = {"government", "corporation", "politician", "celebrity", "scientist", "illuminati", "aliens"};
char *verbs[] = {"control", "manipulate", "conspire", "cover up", "hide", "lie", "deceive"};
char *adjectives[] = {"secret", "hidden", "mysterious", "sinister", "evil", "powerful", "corrupt"};

void generate_sentences(Sentence *sentences, int num_sentences) {
    srand(time(NULL));

    for (int i = 0; i < num_sentences; i++) {
        int num_words = rand() % MAX_SENTENCES + 1;
        sentences->lengths[i] = num_words;
        sentences->words[i] = malloc((num_words + 1) * sizeof(char *));

        for (int j = 0; j < num_words; j++) {
            int noun_index = rand() % sizeof(nouns) / sizeof(char *);
            int verb_index = rand() % sizeof(verbs) / sizeof(char *);
            int adj_index = rand() % sizeof(adjectives) / sizeof(char *);

            char *word = malloc((MAX_LENGTH + 1) * sizeof(char));
            sprintf(word, "%s %s %s", nouns[noun_index], verbs[verb_index], adjectives[adj_index]);
            sentences->words[i][j] = word;
        }
        sentences->words[i][num_words] = NULL;
    }
}

void print_sentences(Sentence *sentences, int num_sentences) {
    for (int i = 0; i < num_sentences; i++) {
        printf("Sentence %d: ", i + 1);
        for (int j = 0; sentences->words[i][j]!= NULL; j++) {
            printf("%s ", sentences->words[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Sentence sentences;
    generate_sentences(&sentences, MAX_SENTENCES);
    print_sentences(&sentences, MAX_SENTENCES);

    return 0;
}