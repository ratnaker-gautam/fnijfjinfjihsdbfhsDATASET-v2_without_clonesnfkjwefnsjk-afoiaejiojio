//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[])
{
    FILE *file;
    char ch, word[100];
    int i = 0, j, k, count = 0;
    float prob_spam;

    // Open the input file
    file = fopen("input.txt", "r");

    // Check if file is opened successfully
    if (file == NULL)
    {
        printf("Error opening input file\n");
        exit(1);
    }

    // Read the words from the file
    while ((ch = fgetc(file))!= EOF)
    {
        if (isalpha(ch))
        {
            word[i++] = tolower(ch);
        }
        else if (i > 0)
        {
            word[i] = '\0';
            i = 0;

            // Calculate the probability of the word being spam
            prob_spam = 0.0;
            for (j = 0; j < strlen(word); j++)
            {
                if (isalpha(word[j]))
                {
                    if (word[j] == 'a' || word[j] == 'e' || word[j] == 'i' || word[j] == 'o' || word[j] == 'u')
                    {
                        prob_spam += 0.1;
                    }
                    else
                    {
                        prob_spam += 0.01;
                    }
                }
            }

            // Check if the word is spam
            if (prob_spam >= 0.5)
            {
                printf("%s is spam\n", word);
                count++;
            }
            else
            {
                printf("%s is not spam\n", word);
            }
        }
    }

    // Close the input file
    fclose(file);

    // Print the total number of spam words
    printf("Total number of spam words: %d\n", count);

    return 0;
}