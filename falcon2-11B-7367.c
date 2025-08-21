//Falcon2-11B DATASET v1.0 Category: Cat Language Translator ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void translate(char* input, char* output, int length) {
    int i = 0;
    int j = 0;
    char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
    char letter[MAX_LENGTH];

    for(i = 0; i < length; i++) {
        if(!isalpha(input[i])) {
            continue;
        }

        if(i + 1 < length && (isalpha(input[i]) && isalpha(input[i+1]))) {
            letter[j] = input[i];
            j++;
        }

        if(j == MAX_LENGTH) {
            j = 0;
            letter[j] = input[i];
            j++;
        }
    }

    for(i = 0; i < length; i++) {
        if(isalpha(input[i])) {
            if(j == 0) {
                output[i] = alphabet[i % 26];
            } else {
                output[i] = letter[j];
                j++;
            }
        } else {
            output[i] = input[i];
        }
    }
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Enter a sentence: ");
    fgets(input, MAX_LENGTH, stdin);

    translate(input, output, strlen(input));

    printf("Translation: %s\n", output);

    return 0;
}