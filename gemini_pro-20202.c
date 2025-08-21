//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct cat_word {
    char *english;
    char *cat;
};

struct cat_word dictionary[] = {
    {"hello", "meow"},
    {"goodbye", "purr"},
    {"thank you", "mrrp"},
    {"please", "prrr"},
    {"no", "hiss"},
    {"yes", "chirp"},
    {"food", "nom nom"},
    {"water", "lap lap"},
    {"play", "pounce"},
    {"sleep", "zzz"}
};

int dictionary_size = sizeof(dictionary) / sizeof(struct cat_word);

char *translate_to_cat(char *english) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(english, dictionary[i].english) == 0) {
            return dictionary[i].cat;
        }
    }

    return NULL;
}

char *translate_to_english(char *cat) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(cat, dictionary[i].cat) == 0) {
            return dictionary[i].english;
        }
    }

    return NULL;
}

int main() {
    char *english = "hello";
    char *cat = translate_to_cat(english);

    printf("%s in cat language is %s\n", english, cat);

    char *english2 = translate_to_english(cat);

    printf("%s in english is %s\n", cat, english2);

    return 0;
}