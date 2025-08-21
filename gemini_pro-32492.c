//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define Alien Language Dictionary
char *alien_dict[] = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j",
    "k", "l", "m", "n", "o", "p", "q", "r", "s", "t",
    "u", "v", "w", "x", "y", "z", " "
};

// Define English Language Dictionary
char *english_dict[] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J",
    "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T",
    "U", "V", "W", "X", "Y", "Z", " "
};

// Translate Alien to English
char *alien_to_english(char *alien) {
    char *english = (char *)malloc(strlen(alien) + 1);
    for (int i = 0; i < strlen(alien); i++) {
        for (int j = 0; j < 27; j++) {
            if (strcmp(alien[i], alien_dict[j]) == 0) {
                english[i] = english_dict[j];
                break;
            }
        }
    }
    english[strlen(alien)] = '\0';
    return english;
}

// Translate English to Alien
char *english_to_alien(char *english) {
    char *alien = (char *)malloc(strlen(english) + 1);
    for (int i = 0; i < strlen(english); i++) {
        for (int j = 0; j < 27; j++) {
            if (strcmp(english[i], english_dict[j]) == 0) {
                alien[i] = alien_dict[j];
                break;
            }
        }
    }
    alien[strlen(english)] = '\0';
    return alien;
}

// Main Function
int main() {
    // Get Alien Text
    char *alien_text = "a b c d e f g h i j k l m n o p q r s t u v w x y z";

    // Translate Alien to English
    char *english_text = alien_to_english(alien_text);

    // Print English Translation
    printf("English Translation: %s\n", english_text);

    // Get English Text
    char *english_text2 = "A B C D E F G H I J K L M N O P Q R S T U V W X Y Z";

    // Translate English to Alien
    char *alien_text2 = english_to_alien(english_text2);

    // Print Alien Translation
    printf("Alien Translation: %s\n", alien_text2);

    return 0;
}