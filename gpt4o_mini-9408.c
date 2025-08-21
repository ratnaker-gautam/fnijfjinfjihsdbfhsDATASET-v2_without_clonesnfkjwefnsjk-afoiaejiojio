//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: medieval
#include <stdio.h>
#include <string.h>

// A humble medieval function to check if a string is a palindrome.
int is_palindrome(const char *str)
{
    int left = 0;
    int right = strlen(str) - 1;

    // While the left pointer be less than the right pointer
    while (left < right)
    {
        // Compare the characters at both ends
        if (str[left] != str[right])
        {
            return 0; // Return false if mismatch is found
        }
        left++;
        right--;
    }

    return 1; // Return true if all characters matched
}

// A noble function to gather the input from the weary traveler.
void gather_input(char *input)
{
    printf("Hark, noble traveler! Speak thy word for the checking of palindromes: ");
    fgets(input, 100, stdin); // Read a line of text from the traveler

    // Stripping the newline character, if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n')
    {
        input[len - 1] = '\0';
    }
}

//A fine function to relay the results of the quest.
void relay_results(int result, const char *input)
{
    if (result)
    {
        printf("Verily! The word '%s' is a palindrome, a marvel of symmetry!\n", input);
    }
    else
    {
        printf("Alas, the word '%s' is not a palindrome. A tale of two ends, it seems!\n", input);
    }
}

int main(void)
{
    char input[100]; // A parchment of space to hold the travelers' words

    // As the sun sets and the stars twinkle, gather the input
    gather_input(input);
    
    // Invoke the ancient magic to check if it be a palindrome
    int result = is_palindrome(input);
    
    // Relay the findings to the worthy wanderer
    relay_results(result, input);

    return 0; // The quest ends, returning to the realm of C!
}