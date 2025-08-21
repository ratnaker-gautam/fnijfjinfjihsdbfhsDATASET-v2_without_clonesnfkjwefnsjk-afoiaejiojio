//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *command;
    char *translation;
} command_translation;

command_translation cat_translations[] = {
    {"print", "meow out"},
    {"if", "feline pondering"},
    {"else", "alternative feline thought"},
    {"while", "persistent feline loop"},
    {"for", "feline repetition"},
    {"int", "feline integer"},
    {"float", "feline decimal"},
    {"double", "feline decimal with milk"},
    {"void", "empty feline bowl"},
    {"return", "exit feline thought process"},
    {"scanf", "feline senses input"},
    {"printf", "meow out human understanding"},
    {"malloc", "reserve space for feline treats"},
    {"free", "discard feline treats"},
    {"puts", "puts feline food dish"},
    {"gets", "gets feline whiskers"},
    {"strlen", "counts feline fur length"},
    {"strcpy", "copies feline paw print"},
    {"strcmp", "compares feline meows"},
    {"strcat", "concatenates feline purrs"},
    {"fopen", "opens feline can of tuna"},
    {"fclose", "closes feline can of tuna"},
    {"fwrite", "writes feline meal to file"},
    {"fread", "reads feline meal from file"},
    {"perror", "meows with error information"},
    {"exit", "exits feline life gracefully"}
};

void translate_command(char *input) {
    int i;
    for (i = 0; i < sizeof(cat_translations) / sizeof(command_translation); i++) {
        if (strcmp(input, cat_translations[i].command) == 0) {
            printf("%s: %s\n", input, cat_translations[i].translation);
            return;
        }
    }
    printf("Unknown command: %s\n", input);
}

int main() {
    char command[100];

    while (1) {
        printf("Feline C Programmer: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';
        translate_command(command);
    }

    return 0;
}