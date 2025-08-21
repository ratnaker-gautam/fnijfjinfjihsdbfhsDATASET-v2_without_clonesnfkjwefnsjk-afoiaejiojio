//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: thoughtful
#include <stdio.h>
#include <string.h>

char* translate(char* text) {
    char* translated = (char*)malloc(strlen(text) + 1);
    if (!translated) {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    for (int i = 0; i < strlen(text); i++) {
        if (text[i] == 'a') {
            translated[i] = 'x';
        } else if (text[i] == 'b') {
            translated[i] = 'z';
        } else if (text[i] == 'c') {
            translated[i] = 'w';
        } else if (text[i] == 'd') {
            translated[i] = 'y';
        } else if (text[i] == 'e') {
            translated[i] = 'u';
        } else if (text[i] == 'f') {
            translated[i] = 't';
        } else if (text[i] == 'g') {
            translated[i] ='s';
        } else if (text[i] == 'h') {
            translated[i] = 'r';
        } else if (text[i] == 'i') {
            translated[i] = 'p';
        } else if (text[i] == 'j') {
            translated[i] = 'o';
        } else if (text[i] == 'k') {
            translated[i] = 'n';
        } else if (text[i] == 'l') {
            translated[i] ='m';
        } else if (text[i] =='m') {
            translated[i] = 'i';
        } else if (text[i] == 'n') {
            translated[i] = 'q';
        } else if (text[i] == 'o') {
            translated[i] = 'k';
        } else if (text[i] == 'p') {
            translated[i] = 'l';
        } else if (text[i] == 'q') {
            translated[i] = 'e';
        } else if (text[i] == 'r') {
            translated[i] = 'd';
        } else if (text[i] =='s') {
            translated[i] = 'f';
        } else if (text[i] == 't') {
            translated[i] = 'g';
        } else if (text[i] == 'u') {
            translated[i] = 'h';
        } else if (text[i] == 'v') {
            translated[i] = 'c';
        } else if (text[i] == 'w') {
            translated[i] = 'b';
        } else if (text[i] == 'x') {
            translated[i] = 'a';
        } else if (text[i] == 'y') {
            translated[i] = 'v';
        } else if (text[i] == 'z') {
            translated[i] = 'w';
        } else {
            translated[i] = text[i];
        }
    }

    translated[strlen(text)] = '\0';
    return translated;
}

int main() {
    char* text = "hello world";
    char* translated = translate(text);
    if (translated) {
        printf("Translated text: %s\n", translated);
        free(translated);
    } else {
        printf("Translation failed.\n");
    }
    return 0;
}