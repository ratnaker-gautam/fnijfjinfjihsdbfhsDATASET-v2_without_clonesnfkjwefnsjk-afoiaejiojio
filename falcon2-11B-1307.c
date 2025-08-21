//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to replace all occurrences of a character in a string
void replace_character(char* str, char old_char, char new_char)
{
    int length = strlen(str);
    for (int i = 0; i < length; i++)
    {
        if (str[i] == old_char)
        {
            str[i] = new_char;
        }
    }
}

// Function to count the number of occurrences of a character in a string
int count_occurrences(char* str, char ch)
{
    int count = 0;
    for (int i = 0; i < strlen(str); i++)
    {
        if (str[i] == ch)
        {
            count++;
        }
    }
    return count;
}

// Function to reverse a string
void reverse_string(char* str)
{
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++)
    {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Main function
int main()
{
    char str[100];
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Replace all occurrences of 'a' with 'b'
    replace_character(str, 'a', 'b');

    // Count the number of occurrences of 'a'
    int a_count = count_occurrences(str, 'a');
    printf("Number of occurrences of 'a': %d\n", a_count);

    // Reverse the string
    reverse_string(str);

    // Print the reversed string
    printf("Reversed string: %s\n", str);

    return 0;
}