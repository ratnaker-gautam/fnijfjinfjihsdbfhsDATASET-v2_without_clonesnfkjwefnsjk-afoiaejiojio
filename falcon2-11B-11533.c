//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char str[100];
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    
    char *words[100];
    int num_words = 0;
    char *word = strtok(str, " ");
    
    while (word!= NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }
    
    int num_errors = 0;
    for (int i = 0; i < num_words; i++) {
        if (isalpha(words[i][0])) {
            if (!islower(words[i][0])) {
                words[i][0] = toupper(words[i][0]);
            }
        } else if (isdigit(words[i][0])) {
            if (!isdigit(words[i][0])) {
                words[i][0] = toupper(words[i][0]);
            }
        }
    }
    
    for (int i = 0; i < num_words; i++) {
        if (isalpha(words[i][0])) {
            if (!isalpha(words[i][0])) {
                words[i][0] = toupper(words[i][0]);
            }
        } else if (isdigit(words[i][0])) {
            if (!isdigit(words[i][0])) {
                words[i][0] = toupper(words[i][0]);
            }
        }
    }
    
    printf("Number of errors: %d\n", num_errors);
    
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }
    
    return 0;
}