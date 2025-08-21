//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef struct Word {
    char *word;
    struct Word *next;
} Word;

Word *head = NULL;

void addWord(char *word) {
    Word *newWord = (Word *) malloc(sizeof(Word));
    newWord->word = strdup(word);
    newWord->next = head;
    head = newWord;
}

int countWords(char *filename) {
    int wordCount = 0;
    FILE *file = fopen(filename, "r");
    char buffer[1024];
    char *token;

    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        token = strtok(buffer, " \t\n\r.,;:!?");
        while (token != NULL) {
            addWord(token);
            token = strtok(NULL, " \t\n\r.,;:!?");
            wordCount++;
        }
    }

    fclose(file);
    return wordCount;
}

void printWords() {
    Word *current = head;

    while (current != NULL) {
        printf("%s ", current->word);
        Word *temp = current;
        current = current->next;
        free(temp->word);
        free(temp);
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int wordCount = countWords(argv[1]);
    printf("Word count: %d\n", wordCount);
    printWords();

    while (head != NULL) {
        Word *temp = head;
        head = head->next;
        free(temp->word);
        free(temp);
    }

    return 0;
}