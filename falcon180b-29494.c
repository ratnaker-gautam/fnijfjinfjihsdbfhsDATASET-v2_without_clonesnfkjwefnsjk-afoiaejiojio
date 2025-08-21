//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

// Function to count the frequency of each word in a string
void count_words(char *str, int *word_counts)
{
    char delimiters[] = " \t\n\r\f\v";
    char *token = strtok(str, delimiters);
    while (token!= NULL)
    {
        int i;
        for (i = 0; i < strlen(token); i++)
        {
            if (!isalpha(token[i]))
            {
                token[i] = '\0';
                break;
            }
        }
        word_counts[(int)strtol(token, NULL, 10)]++;
        token = strtok(NULL, delimiters);
    }
}

// Function to print the word counts
void print_word_counts(int *word_counts)
{
    int i;
    for (i = 0; i < 10; i++)
    {
        if (word_counts[i] > 0)
        {
            printf("%d %s\n", word_counts[i], i == 0? "most frequent" : (i == 1? "second most frequent" : (i == 2? "third most frequent" : "other frequent")));
        }
    }
}

// Function to generate a random string of a given length
char *generate_random_string(int length)
{
    char *str = malloc(length + 1);
    if (str == NULL)
    {
        printf("Error: Could not allocate memory\n");
        exit(1);
    }
    int i;
    for (i = 0; i < length; i++)
    {
        str[i] = 'a' + rand() % 26;
    }
    str[length] = '\0';
    return str;
}

int main()
{
    char *str = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. ";
    int word_counts[10] = { 0 };
    count_words(str, word_counts);
    printf("Word counts:\n");
    print_word_counts(word_counts);
    printf("\nRandom string:\n%s\n", generate_random_string(MAX_WORD_LENGTH));
    return 0;
}