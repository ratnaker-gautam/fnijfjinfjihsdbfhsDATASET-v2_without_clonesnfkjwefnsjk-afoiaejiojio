//Gemma-7B DATASET v1.0 Category: Data mining ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 255

int main()
{
    // Scene 1: Gather the evidence
    char str1[] = "A dog was shot in the park.";
    char str2[] = "The victim was a wealthy businessman.";
    char str3[] = "A lone gunman was seen fleeing the scene.";
    char str4[] = "The weapon was a revolver.";

    // Scene 2: Analyze the evidence
    int word_count = count_words(str1);
    int sentence_length = calculate_sentence_length(str1);

    // Scene 3: Draw conclusions
    char conclusion[] = "The perpetrator was a desperate man who committed a crime of passion.";

    // Scene 4: Present the findings
    printf("The evidence suggests that:");
    printf("\n- The victim was a wealthy businessman.");
    printf("\n- A lone gunman was seen fleeing the scene.");
    printf("\n- The weapon was a revolver.");
    printf("\n- The perpetrator was a desperate man who committed a crime of passion.");

    return 0;
}

int count_words(char *str)
{
    int word_count = 0;
    char *token = strtok(str, " ");

    while (token)
    {
        word_count++;
        token = strtok(NULL, " ");
    }

    return word_count;
}

int calculate_sentence_length(char *str)
{
    int sentence_length = 0;
    char *word = strchr(str, '.');

    if (word)
    {
        sentence_length = word - str;
    }

    return sentence_length;
}