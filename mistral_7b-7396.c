//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORDS_COUNT 50

int syllables(const char *word);
void print_haiku();

int main() {
    srand(time(NULL));
    print_haiku();
    return 0;
}

int syllables(const char *word) {
    int syllable_count = 0;
    int last_vowel_index = -1;

    for (size_t i = 0; word[i]; i++) {
        if (strchr("aeiouAEIOU", word[i])) {
            if (last_vowel_index == -1) {
                syllable_count++;
            }
            last_vowel_index = i;
        } else if (last_vowel_index != -1 && word[i] != 'n') {
            syllable_count++;
            last_vowel_index = -1;
        }
    }

    if (last_vowel_index != -1) {
        syllable_count++;
    }

    return syllable_count;
}

void print_haiku() {
    char words[WORDS_COUNT][20];
    int syllables_sum = 0;
    int line_syllables[3] = {5, 7, 5};

    for (size_t i = 0; i < WORDS_COUNT; i++) {
        printf("Enter word %d: ", i + 1);
        fgets(words[i], sizeof(words[i]), stdin);
        words[i][strcspn(words[i], "\n")] = '\0';
        syllables_sum += syllables(words[i]);
    }

    if (syllables_sum != 17) {
        printf("The sum of syllables for all entered words is not equal to 17. Exiting...\n");
        return;
    }

    int line_index = 0;
    printf("\nRandom Haiku:\n");

    for (int i = 0; i < 3; i++) {
        int line_syllables_sum = 0;

        for (size_t j = 0; j < WORDS_COUNT && line_syllables_sum < line_syllables[i]; j++) {
            line_syllables_sum += syllables(words[j]);
            printf("%s ", words[j]);
        }

        printf("\n");
        line_index++;
    }
}