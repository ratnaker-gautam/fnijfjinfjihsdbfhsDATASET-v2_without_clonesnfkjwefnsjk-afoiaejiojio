//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the maximum allowed input length.
#define MAX_INPUT_LENGTH 1024

// Define the list of allowed characters.
const char* allowed_chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

// Define the list of disallowed characters.
const char* disallowed_chars = "!@#$%^&*()[]{};:'\"\\|<>,?/`~";

// Define the list of disallowed substrings.
const char* disallowed_substrings[] = {
    "script",
    "javascript",
    "vbscript",
    "html",
    "css",
    "sql",
    "php",
    "asp",
    "jsp",
    "exe",
    "dll",
    "com",
    "sys",
    "reg",
    "cmd",
    "powershell",
    "bash"
};

// Function to check if a character is allowed.
bool is_char_allowed(char c)
{
    return strchr(allowed_chars, c) != NULL;
}

// Function to check if a character is disallowed.
bool is_char_disallowed(char c)
{
    return strchr(disallowed_chars, c) != NULL;
}

// Function to check if a substring is disallowed.
bool is_substring_disallowed(const char* substring)
{
    for (int i = 0; i < (sizeof(disallowed_substrings) / sizeof(disallowed_substrings[0])); i++)
    {
        if (strstr(substring, disallowed_substrings[i]) != NULL)
        {
            return true;
        }
    }

    return false;
}

// Function to sanitize a string.
void sanitize_string(char* string)
{
    // Iterate over the string.
    for (int i = 0; i < strlen(string); i++)
    {
        // If the character is disallowed, replace it with a space.
        if (is_char_disallowed(string[i]))
        {
            string[i] = ' ';
        }
    }

    // Iterate over the string again.
    for (int i = 0; i < strlen(string); i++)
    {
        // If the character is not allowed, replace it with a space.
        if (!is_char_allowed(string[i]))
        {
            string[i] = ' ';
        }
    }

    // Iterate over the string a third time.
    for (int i = 0; i < strlen(string); i++)
    {
        // If the character is the start of a disallowed substring, replace the entire substring with spaces.
        if (is_substring_disallowed(&string[i]))
        {
            for (int j = i; j < (i + strlen(disallowed_substrings[i])); j++)
            {
                string[j] = ' ';
            }
        }
    }
}

// Function to get a sanitized string from the user.
char* get_sanitized_string(const char* prompt)
{
    // Prompt the user for input.
    printf("%s\n", prompt);

    // Read the input from the user.
    char input[MAX_INPUT_LENGTH];
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Sanitize the input.
    sanitize_string(input);

    // Return the sanitized input.
    return strdup(input);
}

int main()
{
    // Get the user's input.
    char* input = get_sanitized_string("Enter your input: ");

    // Print the sanitized input.
    printf("Sanitized input: %s\n", input);

    // Free the memory allocated for the input.
    free(input);

    return 0;
}