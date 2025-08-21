//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: medieval
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORDS 500
#define MAX_LENGTH 20

typedef struct {
    char word[MAX_LENGTH];
    int count;
} Word;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[MAX_LENGTH];
    int i, j, k, count;
    Word wtable[MAX_WORDS];

    if(argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    for(i = 0; i < MAX_WORDS; i++) {
        wtable[i].word[0] = '\0';
        wtable[i].count = 0;
    }

    while(fgets(line, sizeof(line), file)!= NULL) {
        count = 0;
        for(k = 0; k < strlen(line); k++) {
            if(isalpha(line[k])) {
                strcpy(word, &line[k]);
                j = 0;
                while(j < strlen(word)) {
                    word[j] = tolower(word[j]);
                    j++;
                }
                for(i = 0; i < MAX_WORDS; i++) {
                    if(strcmp(wtable[i].word, word) == 0) {
                        wtable[i].count++;
                        break;
                    }
                }
                if(i == MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }
            }
        }
    }

    printf("Word\tFrequency\n");
    for(i = 0; i < MAX_WORDS; i++) {
        if(wtable[i].word[0]!= '\0') {
            printf("%s\t%d\n", wtable[i].word, wtable[i].count);
        }
    }

    fclose(file);
    return 0;
}