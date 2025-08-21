//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// Function to check if a word is in the dictionary
int check_word(char *word) {
    FILE *dict;
    char ch;
    int found = 0;
    dict = fopen("dictionary.txt", "r");
    if (dict == NULL) {
        printf("Dictionary not found.\n");
        exit(1);
    }
    while ((ch = fgetc(dict))!= EOF) {
        if (tolower(ch) == tolower(word[0])) {
            found = 1;
            break;
        }
    }
    fclose(dict);
    return found;
}

// Function to suggest corrections for a misspelled word
void suggest_corrections(char *word) {
    FILE *dict;
    char ch;
    int i = 0;
    dict = fopen("dictionary.txt", "r");
    if (dict == NULL) {
        printf("Dictionary not found.\n");
        exit(1);
    }
    while ((ch = fgetc(dict))!= EOF) {
        if (tolower(ch) == tolower(word[0])) {
            printf("%s\n", word);
            while ((ch = fgetc(dict))!= EOF) {
                if (tolower(ch)!= tolower(word[i])) {
                    printf("%c", ch);
                } else {
                    printf("%c", word[i]);
                }
                i++;
            }
            printf("\n");
        }
    }
    fclose(dict);
}

int main() {
    char word[100];
    char sentence[1000];
    int i = 0;
    printf("Enter a sentence:\n");
    fgets(sentence, 1000, stdin);
    while (sentence[i]!= '\0') {
        if (isalpha(sentence[i])) {
            strncpy(word, &sentence[i], 100);
            word[strcspn(word, " ")] = '\0';
            if (!check_word(word)) {
                suggest_corrections(word);
            }
        }
        i++;
    }
    return 0;
}