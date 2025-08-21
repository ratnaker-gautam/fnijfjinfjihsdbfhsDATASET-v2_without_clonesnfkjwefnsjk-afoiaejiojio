//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

// Function to generate a random string of given length
char *generate_random_string(int length) {
    char *string = malloc(length + 1);
    if (string == NULL) {
        printf("Error: Failed to allocate memory\n");
        exit(1);
    }

    for (int i = 0; i < length; i++) {
        string[i] = 'a' + rand() % 26;
    }
    string[length] = '\0';

    return string;
}

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char *theory, int length) {
    char *subjects[MAX_WORDS] = {"government", "aliens", "illuminati", "chemtrails", "9/11", "moon landing", "flat earth", "vaccines", "climate change", "big pharma"};
    char *verbs[MAX_WORDS] = {"is hiding", "is controlling", "is manipulating", "caused", "was a hoax", "is a lie", "doesn't exist", "is dangerous", "is a scam", "is a myth"};
    char *objects[MAX_WORDS] = {"the truth", "our minds", "the world", "history", "reality", "the future", "science", "medicine", "the environment", "our health"};

    srand(time(NULL));

    int num_words = rand() % MAX_WORDS + 3; // Generate between 3 and 10 words

    for (int i = 0; i < num_words; i++) {
        int word_type = rand() % 3; // Choose between subject, verb, and object

        switch (word_type) {
            case 0:
                strcat(theory, subjects[rand() % MAX_WORDS]);
                strcat(theory, " ");
                break;
            case 1:
                strcat(theory, verbs[rand() % MAX_WORDS]);
                strcat(theory, " ");
                break;
            case 2:
                strcat(theory, objects[rand() % MAX_WORDS]);
                if (i!= num_words - 1) {
                    strcat(theory, ", ");
                }
                break;
        }
    }
}

int main() {
    int length = rand() % MAX_LENGTH + 10; // Generate a theory with length between 10 and 30 words

    char *theory = malloc(length + 1);
    if (theory == NULL) {
        printf("Error: Failed to allocate memory\n");
        exit(1);
    }

    generate_conspiracy_theory(theory, length);

    printf("Random conspiracy theory: %s\n", theory);

    free(theory);
    return 0;
}