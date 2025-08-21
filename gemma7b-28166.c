//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

int main()
{
    char input[100];
    char output[100];

    printf("Enter a sentence in C Cat Language: ");
    fgets(input, 100, stdin);

    // Translate the sentence
    translate(input, output);

    // Print the translated sentence
    printf("Translated sentence: %s", output);

    return 0;
}

void translate(char *input, char *output)
{
    char *words[100];
    int i = 0;
    int numWords = 0;

    // Split the input sentence into words
    words[numWords++] = strtok(input, " ");

    // Translate each word
    for (i = 0; words[i] != NULL; i++)
    {
        translateWord(words[i], output);
    }

    // Concatenate the translated words into the output sentence
    output[0] = '\0';
    for (i = 0; words[i] != NULL; i++)
    {
        strcat(output, words[i]);
        strcat(output, " ");
    }

    // Remove the trailing space
    output[strcspn(output, " ") - 1] = '\0';
}

void translateWord(char *word, char *translatedWord)
{
    // Translate the word
    switch (word[0])
    {
        case 'a':
            translatedWord[0] = 'A';
            break;
        case 'e':
            translatedWord[0] = 'E';
            break;
        case 'i':
            translatedWord[0] = 'I';
            break;
        case 'o':
            translatedWord[0] = 'O';
            break;
        case 'u':
            translatedWord[0] = 'U';
            break;
    }

    translatedWord[1] = '\0';
}