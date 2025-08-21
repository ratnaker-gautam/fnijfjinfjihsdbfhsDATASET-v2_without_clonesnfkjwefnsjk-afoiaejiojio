//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

struct word {
    char text[MAX_WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];
int num_words;

void load_words(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Error loading words from file '%s'\n", filename);
        exit(1);
    }

    num_words = 0;
    while (fscanf(f, "%s", words[num_words].text)!= EOF) {
        words[num_words].length = strlen(words[num_words].text);
        num_words++;
    }

    fclose(f);
}

void shuffle_words() {
    for (int i = 0; i < num_words; i++) {
        int j = rand() % num_words;
        struct word temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }
}

void print_word(const struct word *word) {
    for (int i = 0; i < word->length; i++) {
        putchar(word->text[i]);
        usleep(100000); // 100ms delay between characters
    }
    putchar('\n');
}

int main() {
    srand(time(NULL));

    load_words("words.txt");
    shuffle_words();

    int correct_words = 0;
    int total_words = 0;
    int start_time = time(NULL);

    for (int i = 0; i < num_words; i++) {
        printf("Type the word '%s': ", words[i].text);
        fflush(stdout);

        char input[MAX_WORD_LENGTH];
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, words[i].text) == 0) {
            correct_words++;
        }

        total_words++;

        if (total_words % 10 == 0) {
            int elapsed_time = time(NULL) - start_time;
            int words_per_minute = (60 * total_words) / elapsed_time;
            printf("You typed %d words correctly out of %d (%d WPM)\n", correct_words, total_words, words_per_minute);
        }
    }

    return 0;
}