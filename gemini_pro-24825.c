//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
// A tale of love and wordly strife,
// Where frequency counts seek respite.

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// A garden of words, where love blooms,
// A lexicon of passion, fate's loom.
typedef struct {
    char *word;
    int count;
} WordNode;

// A love-sick bard, thy words to count,
// To measure the depths of thy profound fount.
int compareWords(const void *a, const void *b) {
    WordNode *n1 = (WordNode *)a;
    WordNode *n2 = (WordNode *)b;
    return strcmp(n1->word, n2->word);
}

// A Friar Laurence, wise and keen,
// To tend the words, their secrets seen.
void countWords(char *text, WordNode **words, int *wordCount) {
    char *token = strtok(text, " ,.-!?");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(words[i]->word, token) == 0) {
                words[i]->count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            words[*wordCount] = malloc(sizeof(WordNode));
            words[*wordCount]->word = malloc(strlen(token) + 1);
            strcpy(words[*wordCount]->word, token);
            words[*wordCount]->count = 1;
            (*wordCount)++;
        }
        token = strtok(NULL, " ,.-!?");
    }
}

// A Mercutio, quick with wit and jest,
// To sort the words, to lay them at rest.
void sortWords(WordNode **words, int wordCount) {
    qsort(words, wordCount, sizeof(WordNode *), compareWords);
}

// A chorus, to sing the tale anew,
// To count the words, both old and new.
int main() {
    // From fair Verona, tales of woe,
    // A star-crossed love, its story we'll know.
    char text[] =
        "But soft! what light through yonder window breaks? "
        "It is the east, and Juliet is the sun. "
        "Arise, fair sun, and kill the envious moon, "
        "Who is already sick and pale with grief, "
        "That thou her maid art far more fair than she."
        "Be not her maid, since she is envious; "
        "Her vestal livery is but sick and green, "
        "And none but fools do wear it; cast it off. "
        "It is my lady, O, it is my love! "
        "O, that I knew a name to call it by."
        "It is my cousin that she calls my name; "
        "O, that dear saint, that courteous saint, "
        "How fair she is! how she revives her name!"
        "Did my heart love till now? for I ne'er saw true beauty till this night.";

    // A list of words, as the story unfolds,
    // Their frequency, a tale yet untold.
    WordNode **words = malloc(sizeof(WordNode *) * 1000);
    int wordCount = 0;

    // Friar Laurence tends the words with care,
    // Counting each one, both near and far.
    countWords(text, words, &wordCount);

    // Mercutio sorts the words with glee,
    // To bring order to this verbal sea.
    sortWords(words, wordCount);

    // A chorus sings the tale anew,
    // Displaying words, both old and new.
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i]->word, words[i]->count);
    }

    // As the curtain falls, the tale is done,
    // The words have spoken, their story begun.
    for (int i = 0; i < wordCount; i++) {
        free(words[i]->word);
        free(words[i]);
    }
    free(words);
    return 0;
}