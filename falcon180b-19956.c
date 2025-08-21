//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char delimiters[] = ",.!?;:()[]{}<>-=+";
    int numWords = 0;
    WordCount words[MAX_WORDS];

    if(argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while(fgets(line, 1024, file)!= NULL) {
        char *wordStart = line;
        char *wordEnd = strpbrk(line, delimiters);

        while(wordEnd!= NULL) {
            int wordLength = wordEnd - wordStart;

            if(wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                strncpy(words[numWords].word, wordStart, MAX_WORD_LENGTH);
                words[numWords].word[wordLength] = '\0';
                words[numWords].count++;
                numWords++;
            }

            wordStart = wordEnd + 1;
            wordEnd = strpbrk(wordStart, delimiters);
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for(int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}