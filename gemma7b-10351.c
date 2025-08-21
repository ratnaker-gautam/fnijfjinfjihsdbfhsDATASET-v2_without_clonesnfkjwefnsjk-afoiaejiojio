//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Define the Spam Detection Function
int spam_detection(char *text)
{
    // Count the number of exclamation marks and question marks
    int num_exclamation_marks = 0;
    int num_question_marks = 0;
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == '!')
            num_exclamation_marks++;
        else if (text[i] == '?')
            num_question_marks++;
    }

    // Check if the text contains certain keywords
    char *keywords[] = {"free", "lottery", "miracle", "miracle"};
    for (int i = 0; i < 4; i++)
    {
        if (strstr(text, keywords[i]) != NULL)
            return 1;
    }

    // Check if the text contains capital letters
    int num_capital_letters = 0;
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (isupper(text[i]))
            num_capital_letters++;
    }

    // If the text contains a high number of exclamation marks, question marks, keywords, or capital letters, return 1
    if (num_exclamation_marks > 3 || num_question_marks > 3 || num_capital_letters > 5)
        return 1;

    return 0;
}

int main()
{
    char text[] = "This is a spam email with lots of exclamation marks and question marks! You should not click on the links in this email.";

    if (spam_detection(text) == 1)
    {
        printf("Spam detected!\n");
    }
    else
    {
        printf("No spam detected.\n");
    }

    return 0;
}