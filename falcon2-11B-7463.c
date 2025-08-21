//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <string.h>

// Function to count the frequency of words in a sentence
int countFrequency(char* sentence, char* word)
{
    int count = 0;
    int i = 0;
    
    // Iterate through each character in the sentence
    while (sentence[i]!= '\0')
    {
        if (sentence[i] == word[0])
        {
            int j = 0;
            
            // Iterate through each character in the word
            while (word[j]!= '\0' && sentence[i + j]!= '\0')
            {
                if (word[j] == sentence[i + j])
                {
                    j++;
                }
                else
                {
                    break;
                }
            }
            
            if (j == strlen(word))
            {
                count++;
            }
        }
        
        i++;
    }
    
    return count;
}

int main()
{
    char sentence[100];
    char word[10];
    
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove the newline character from the end of the sentence
    sentence[strcspn(sentence, "\n")] = '\0';
    
    // Get the word from the user
    printf("Enter a word to count: ");
    fgets(word, sizeof(word), stdin);
    
    // Remove the newline character from the end of the word
    word[strcspn(word, "\n")] = '\0';
    
    // Count the frequency of the word in the sentence
    int frequency = countFrequency(sentence, word);
    
    // Print the frequency of the word
    printf("The word '%s' appears %d times in the sentence.\n", word, frequency);
    
    return 0;
}