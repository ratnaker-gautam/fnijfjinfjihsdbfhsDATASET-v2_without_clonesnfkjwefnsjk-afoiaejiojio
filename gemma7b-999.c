//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20

int main()
{
    char text[1000];
    printf("Enter text: ");
    fgets(text, 1000, stdin);

    // Remove punctuation and convert to lowercase
    char *p = text;
    while (*p)
    {
        if (ispunct(*p))
            *p = '\0';
        *p = tolower(*p);
        p++;
    }

    // Split the text into words
    char words[MAX_WORD_LENGTH][MAX_WORD_LENGTH];
    int word_count = 0;
    p = text;
    while (*p)
    {
        char word[MAX_WORD_LENGTH] = "";
        int i = 0;
        while (*p && !isalnum(*p))
        {
            word[i] = *p;
            i++;
            p++;
        }
        word[i] = '\0';
        if (strcmp(word, "") != 0)
        {
            strcpy(words[word_count], word);
            word_count++;
        }
    }

    // Analyze the words
    int spam_score = 0;
    for (int i = 0; i < word_count; i++)
    {
        if (strcmp(words[i], "free") == 0)
            spam_score++;
        if (strcmp(words[i], "lottery") == 0)
            spam_score++;
        if (strcmp(words[i], "prize") == 0)
            spam_score++;
    }

    // Display the spam score
    printf("Spam score: %d\n", spam_score);

    return 0;
}