//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Create a funny struct of FrequencyCounter
typedef struct FrequencyCounter {
    char *word;
    int count;
} FrequencyCounter;

//Create a funny function to compare the word counts
int compareFrequencyCounter(const void *a, const void *b) {
    const FrequencyCounter *fa = (const FrequencyCounter *)a;
    const FrequencyCounter *fb = (const FrequencyCounter *)b;
    return fb->count - fa->count;
}

int main() {
    //Declare a funny array of words
    char *words[] = {
        "antelope", "badger", "camel", "dingo", "elephant", "frog", "goat", "hippopotamus", "iguana", "jackal",
        "kangaroo", "lemur", "monkey", "newt", "orangutan", "panda", "quail", "rabbit", "snake", "tiger", "unicorn",
        "vulture", "whale", "x-ray", "yak", "zebra"
    };

    //Declare a funny array of FrequencyCounters
    FrequencyCounter frequencyCounters[26];

    //Initialize the FrequencyCounters
    for (int i = 0; i < 26; i++) {
        frequencyCounters[i].word = words[i];
        frequencyCounters[i].count = 0;
    }

    //Get a funny string from the user
    char *inputString = NULL;
    size_t inputStringLength = 0;
    printf("Enter a funny string: ");
    getline(&inputString, &inputStringLength, stdin);

    //Tokenize the input string
    char *token = strtok(inputString, " ");
    while (token != NULL) {
        //Find the FrequencyCounter for the token
        for (int i = 0; i < 26; i++) {
            if (strcmp(token, frequencyCounters[i].word) == 0) {
                frequencyCounters[i].count++;
                break;
            }
        }

        //Get the next token
        token = strtok(NULL, " ");
    }

    //Sort the FrequencyCounters
    qsort(frequencyCounters, 26, sizeof(FrequencyCounter), compareFrequencyCounter);

    //Print the FrequencyCounters
    printf("The most frequent words in the string are:\n");
    for (int i = 0; i < 26; i++) {
        printf("%s: %d\n", frequencyCounters[i].word, frequencyCounters[i].count);
    }

    //Free the memory allocated for the input string
    free(inputString);

    return 0;
}