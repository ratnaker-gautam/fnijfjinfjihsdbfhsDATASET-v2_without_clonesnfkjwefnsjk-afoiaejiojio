//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define FILE_LIMIT 10

typedef struct {
    char word[BUFFER_SIZE];
    int count;
} WordCount;

void transform_word(char *word) {
    for(int i = 0; word[i]; i++) {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        } else {
            word[i] = ' ';
        }
    }
}

int find_word(WordCount *list, int total, const char *word) {
    for (int i = 0; i < total; i++) {
        if (strcmp(list[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void surreal_speak(char *input_file, char *output_file) {
    FILE *file = fopen(input_file, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", input_file);
        exit(EXIT_FAILURE);
    }

    WordCount word_counts[BUFFER_SIZE] = {0};
    int total_words = 0;
    char buffer[BUFFER_SIZE];
    
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n");
        while (token != NULL) {
            transform_word(token);
            int pos = find_word(word_counts, total_words, token);

            if (pos != -1) {
                word_counts[pos].count++;
            } else if (total_words < BUFFER_SIZE) {
                strcpy(word_counts[total_words].word, token);
                word_counts[total_words].count = 1;
                total_words++;
            }
            token = strtok(NULL, " \n");
        }
    }
    fclose(file);

    FILE *output = fopen(output_file, "w");
    if (!output) {
        fprintf(stderr, "Could not open output file: %s\n", output_file);
        exit(EXIT_FAILURE);
    }

    fprintf(output, "A Surreal Odyssey Through Words:\n\n");
    for (int i = 0; i < total_words; i++) {
        if (word_counts[i].count > 1) {
            fprintf(output, "The word '%s' danced by %d times through the shadows of meaning.\n", 
                    word_counts[i].word, word_counts[i].count);
        } else {
            fprintf(output, "The ethereal word '%s' whispered only once among the echoes.\n", 
                    word_counts[i].word);
        }
    }

    fprintf(output, "\nAnd now, the list of words has flown away into the abyss of forgotten tales.\n");
    
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    surreal_speak(argv[1], argv[2]);
    
    return EXIT_SUCCESS;
}