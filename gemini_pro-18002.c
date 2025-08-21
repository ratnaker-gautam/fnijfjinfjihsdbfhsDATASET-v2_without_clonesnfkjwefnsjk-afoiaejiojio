//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Alien language dictionary
char *alien_dict[] = {
    "Akla", "Flep", "Gloop", "Mup", "Nork", "Oop", "Plep", "Qak", "Rop", "Slop",
    "Tlep", "Uup", "Vop", "Wop", "Xop", "Yup", "Zop", "Aak", "Bop", "Coo", "Doo", "Eep",
    "Foo", "Goo", "Hoo", "Iop", "Joo", "Koo", "Loo", "Moo", "Noo", "Oop", "Poo", "Qoo",
    "Roo", "Soo", "Too", "Uoo", "Voo", "Woo", "Xoo", "Yoo", "Zoo", "Aa", "Bb", "Cc", "Dd",
    "Ee", "Ff", "Gg", "Hh", "Ii", "Jj", "Kk", "Ll", "Mm", "Nn", "Oo", "Pp", "Qq", "Rr",
    "Ss", "Tt", "Uu", "Vv", "Ww", "Xx", "Yy", "Zz"
};

// Function to translate a string from English to Alien
char *translate_to_alien(char *english) {
    char *alien_translation = malloc(strlen(english) * 3 + 1);
    int i = 0;
    int j = 0;

    while (english[i] != '\0') {
        if (english[i] >= 'a' && english[i] <= 'z') {
            alien_translation[j++] = alien_dict[english[i] - 'a'][0];
            alien_translation[j++] = alien_dict[english[i] - 'a'][1];
            alien_translation[j++] = ' ';
        } else if (english[i] >= 'A' && english[i] <= 'Z') {
            alien_translation[j++] = alien_dict[english[i] - 'A'][0];
            alien_translation[j++] = alien_dict[english[i] - 'A'][1];
            alien_translation[j++] = ' ';
        } else {
            alien_translation[j++] = english[i];
        }

        i++;
    }

    alien_translation[j] = '\0';

    return alien_translation;
}

// Function to translate a string from Alien to English
char *translate_to_english(char *alien) {
    char *english_translation = malloc(strlen(alien) / 3 + 1);
    int i = 0;
    int j = 0;

    while (alien[i] != '\0') {
        char *alien_word = malloc(3);
        alien_word[0] = alien[i++];
        alien_word[1] = alien[i++];
        alien_word[2] = '\0';

        int index = -1;
        for (int k = 0; k < 52; k++) {
            if (strcmp(alien_word, alien_dict[k]) == 0) {
                index = k;
                break;
            }
        }

        if (index >= 0) {
            if (index < 26) {
                english_translation[j++] = 'a' + index;
            } else {
                english_translation[j++] = 'A' + index - 26;
            }
        } else {
            english_translation[j++] = alien[i - 2];
        }

        free(alien_word);
    }

    english_translation[j] = '\0';

    return english_translation;
}

// Main function
int main() {
    char english_sentence[] = "Hello, world!";
    char *alien_translation = translate_to_alien(english_sentence);
    printf("Alien translation: %s\n", alien_translation);

    char *english_translation = translate_to_english(alien_translation);
    printf("English translation: %s\n", english_translation);

    free(alien_translation);
    free(english_translation);

    return 0;
}