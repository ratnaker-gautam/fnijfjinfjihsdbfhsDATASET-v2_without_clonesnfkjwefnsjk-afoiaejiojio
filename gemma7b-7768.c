//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define HAM_SPAM_SIZE 200
#define HAM_SPAM_THRESHOLD 10

int main()
{
    char ham_spam[HAM_SPAM_SIZE];
    char* p_ham_spam = ham_spam;

    printf("Enter the text: ");
    fgets(p_ham_spam, HAM_SPAM_SIZE, stdin);

    int ham_spam_score = calculate_ham_spam_score(p_ham_spam);

    if (ham_spam_score > HAM_SPAM_THRESHOLD)
    {
        printf("Spam detected!\n");
    }
    else
    {
        printf("No spam detected.\n");
    }

    return 0;
}

int calculate_ham_spam_score(char* p_text)
{
    int score = 0;

    // Count the number of words that start with "ham" or "spam"
    char* p_word = strstr(p_text, "ham ");
    while (p_word)
    {
        score++;
        p_word = strstr(p_word + 1, "ham ");
    }

    p_word = strstr(p_text, "spam ");
    while (p_word)
    {
        score++;
        p_word = strstr(p_word + 1, "spam ");
    }

    // Count the number of exclamation marks
    char* p_exclamation_mark = strchr(p_text, '!');
    while (p_exclamation_mark)
    {
        score++;
        p_exclamation_mark = strchr(p_exclamation_mark + 1, '!');
    }

    // Count the number of capital letters
    char* p_capital_letter = strpbrk(p_text, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    while (p_capital_letter)
    {
        score++;
        p_capital_letter = strpbrk(p_capital_letter + 1, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    }

    return score;
}