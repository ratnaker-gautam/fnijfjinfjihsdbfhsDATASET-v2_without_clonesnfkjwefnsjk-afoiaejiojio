//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 256

void to_uppercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void reverse_string(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int is_palindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

void concat_with_space(char* dest, const char* src) {
    if (strlen(dest) + strlen(src) + 1 >= MAX_STRING_LENGTH) {
        fprintf(stderr, "Error: Destination string is too short for concatenation.\n");
        return;
    }
    strcat(dest, " ");
    strcat(dest, src);
}

void print_string_attributes(const char* str) {
    printf("String: \"%s\"\n", str);
    printf("Length: %d\n", (int)strlen(str));
    printf("Is Palindrome: %s\n", is_palindrome(str) ? "Yes" : "No");
}

int main() {
    char input_string[MAX_STRING_LENGTH];
    char transformed_string[MAX_STRING_LENGTH];
    
    printf("Welcome to the String Manipulation Program!\n");
    printf("Please enter a string (max %d characters): ", MAX_STRING_LENGTH - 1);
    
    if (fgets(input_string, sizeof(input_string), stdin) != NULL) {
        // Remove trailing newline character from fgets
        input_string[strcspn(input_string, "\n")] = 0;
    } else {
        fprintf(stderr, "Error reading input string.\n");
        return EXIT_FAILURE;
    }
    
    // Copy input string for manipulation
    strncpy(transformed_string, input_string, sizeof(transformed_string));
    
    // Convert to uppercase
    to_uppercase(transformed_string);
    printf("Uppercase: \"%s\"\n", transformed_string);
    
    // Reverse the string
    reverse_string(transformed_string);
    printf("Reversed: \"%s\"\n", transformed_string);
    
    printf("Attributes of the original string:\n");
    print_string_attributes(input_string);
    
    // Concat with another string
    char append_string[MAX_STRING_LENGTH];
    printf("Enter another string to concatenate (max %d characters): ", MAX_STRING_LENGTH - 1);
    
    if (fgets(append_string, sizeof(append_string), stdin) != NULL) {
        append_string[strcspn(append_string, "\n")] = 0;
    } else {
        fprintf(stderr, "Error reading append string.\n");
        return EXIT_FAILURE;
    }
    
    // Concatenate strings
    concat_with_space(input_string, append_string);
    printf("Concatenated string: \"%s\"\n", input_string);
    
    // Print out final attributes
    printf("Final attributes:\n");
    print_string_attributes(input_string);

    // Goodbye message
    printf("Thank you for using the String Manipulation Program!\n");
    return EXIT_SUCCESS;
}