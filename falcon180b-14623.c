//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WORD_LENGTH 10
#define SENTENCE_LENGTH 20
#define PARAGRAPH_LENGTH 5
#define EBOOK_LENGTH 1000

char *generate_word() {
    const char *vowels = "aeiouAEIOU";
    const char *consonants = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
    char *word = malloc(WORD_LENGTH + 1);
    word[0] = consonants[rand() % strlen(consonants)];
    for (int i = 1; i < WORD_LENGTH; i++) {
        if (rand() % 2 == 0) {
            word[i] = vowels[rand() % strlen(vowels)];
        } else {
            word[i] = consonants[rand() % strlen(consonants)];
        }
    }
    word[WORD_LENGTH] = '\0';
    return word;
}

char *generate_sentence() {
    char *sentence = malloc(SENTENCE_LENGTH + 1);
    int word_count = rand() % (SENTENCE_LENGTH - 2) + 3;
    for (int i = 0; i < word_count; i++) {
        char *word = generate_word();
        strcat(sentence, word);
        if (i < word_count - 1) {
            strcat(sentence, " ");
        }
    }
    strcat(sentence, ".");
    return sentence;
}

char *generate_paragraph() {
    char *paragraph = malloc(PARAGRAPH_LENGTH + 1);
    int sentence_count = rand() % (PARAGRAPH_LENGTH - 2) + 3;
    for (int i = 0; i < sentence_count; i++) {
        char *sentence = generate_sentence();
        strcat(paragraph, sentence);
        if (i < sentence_count - 1) {
            strcat(paragraph, " ");
        }
    }
    strcat(paragraph, "\n");
    return paragraph;
}

void generate_ebook(char *filename) {
    FILE *ebook = fopen(filename, "w");
    if (ebook == NULL) {
        printf("Error: could not create ebook file.\n");
        exit(1);
    }
    srand(time(NULL));
    for (int i = 0; i < EBOOK_LENGTH; i++) {
        char *paragraph = generate_paragraph();
        fprintf(ebook, "%s", paragraph);
        free(paragraph);
    }
    fclose(ebook);
    printf("Ebook generated successfully.\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <ebook_filename> <seed>\n", argv[0]);
        return 1;
    }
    generate_ebook(argv[1]);
    return 0;
}