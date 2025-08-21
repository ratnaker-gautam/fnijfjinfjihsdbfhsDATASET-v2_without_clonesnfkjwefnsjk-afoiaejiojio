//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to translate alien language
void translate(char* input) {
    char* vowels[] = {"a", "e", "i", "o", "u"};
    char* consonants[] = {"b", "c", "d", "f", "g", "h", "j", "k", "l", "m", "n", "p", "q", "r", "s", "t", "v", "w", "x", "y", "z"};
    char* vowel_consonant[] = {"va", "ea", "ia", "oa", "ua"};
    char* vowel_vowel[] = {"aa", "ee", "ii", "oo", "uu"};
    char* other[] = {"ay", "ey", "ey", "ow", "oy", "ow", "oy", "ay", "ey", "ey", "ow", "oy"};

    int len = strlen(input);
    int i, j;

    char* output = malloc(len + 1);
    output[len] = '\0';

    for (i = 0; i < len; i++) {
        char c = input[i];
        if (isalpha(c)) {
            if (isupper(c)) {
                output[i] = toupper(c);
            } else {
                output[i] = tolower(c);
            }
        } else {
            output[i] = c;
        }
    }

    for (i = 0; i < len; i++) {
        if (isalpha(input[i])) {
            char c = input[i];
            if (isupper(c)) {
                if (strchr(vowels, c) || strchr(consonants, c)) {
                    output[i] = 'v';
                } else {
                    output[i] = 'c';
                }
            } else {
                if (strchr(vowels, c)) {
                    output[i] = 'v';
                } else {
                    output[i] = 'c';
                }
            }
        }
    }

    for (i = 0; i < len; i++) {
        if (isalpha(output[i])) {
            char c = output[i];
            if (strchr(vowel_consonant, c)) {
                output[i] = 'a';
            } else if (strchr(vowel_vowel, c)) {
                output[i] = 'a';
            } else {
                output[i] = 'e';
            }
        }
    }

    for (i = 0; i < len; i++) {
        if (isalpha(output[i])) {
            char c = output[i];
            if (strchr(other, c)) {
                output[i] = 'a';
            }
        }
    }

    printf("%s\n", output);
}

int main() {
    char input[] = "Hello, world!";
    translate(input);
    return 0;
}