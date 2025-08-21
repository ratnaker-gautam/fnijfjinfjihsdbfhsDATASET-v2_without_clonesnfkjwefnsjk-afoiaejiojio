//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char *text;
    int length;
} TextBlock;

typedef struct {
    TextBlock *blocks;
    int numBlocks;
} EBook;

void addTextBlock(EBook *ebook, char *text) {
    TextBlock *newBlock = malloc(sizeof(TextBlock));
    newBlock->text = strdup(text);
    newBlock->length = strlen(text);
    ebook->blocks = realloc(ebook->blocks, sizeof(TextBlock) * (ebook->numBlocks + 1));
    ebook->blocks[ebook->numBlocks] = *newBlock;
    ebook->numBlocks++;
}

int main() {
    EBook ebook;
    ebook.numBlocks = 0;
    ebook.blocks = NULL;

    char *filename = "example.txt";
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char *line = NULL;
    size_t lineSize = 0;

    while ((getline(&line, &lineSize, file))!= -1) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            addTextBlock(&ebook, word);
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    for (int i = 0; i < ebook.numBlocks; i++) {
        printf("%s\n", ebook.blocks[i].text);
    }

    return 0;
}