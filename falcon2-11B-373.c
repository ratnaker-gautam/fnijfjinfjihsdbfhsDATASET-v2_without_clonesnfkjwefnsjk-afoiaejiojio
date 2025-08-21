//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: future-proof
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100

int main()
{
    // Initialize random seed for reproducibility
    srand(time(NULL));
    
    // Get a random sentence from a file
    FILE *file = fopen("sentences.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file");
        return 1;
    }
    
    char sentence[MAX_SENTENCE_LENGTH];
    fgets(sentence, MAX_SENTENCE_LENGTH, file);
    fclose(file);
    
    // Remove leading and trailing whitespace from the sentence
    sentence[strcspn(sentence, "\n")] = '\0';
    sentence[strcspn(sentence, "\r")] = '\0';
    sentence[strcspn(sentence, " ")] = '\0';
    
    // Convert the sentence to lowercase for case-insensitive sentiment analysis
    for (int i = 0; i < strlen(sentence); i++)
    {
        sentence[i] = tolower(sentence[i]);
    }
    
    // Initialize sentiment score to 0
    int sentiment = 0;
    
    // Count the number of positive words in the sentence
    for (int i = 0; i < strlen(sentence); i++)
    {
        if (isalpha(sentence[i]))
        {
            if (sentence[i] == 't' || sentence[i] == 'h' || sentence[i] == 'y' || sentence[i] == 'i' || sentence[i] == 'w' || sentence[i] =='s' || sentence[i] == 'o')
            {
                sentiment += 1;
            }
        }
    }
    
    // Count the number of negative words in the sentence
    for (int i = 0; i < strlen(sentence); i++)
    {
        if (isalpha(sentence[i]))
        {
            if (sentence[i] == 'n' || sentence[i] == 'o' || sentence[i] =='s' || sentence[i] == 'o' || sentence[i] == 'f' || sentence[i] == 'r' || sentence[i] == 'g' || sentence[i] =='m' || sentence[i] =='s' || sentence[i] == 'o' || sentence[i] =='m' || sentence[i] == 'p' || sentence[i] == 'r' || sentence[i] == 'p' || sentence[i] == 'y')
            {
                sentiment -= 1;
            }
        }
    }
    
    // Print the sentiment score
    printf("Sentiment score: %d\n", sentiment);
    
    return 0;
}