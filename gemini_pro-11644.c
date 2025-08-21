//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: light-weight
#include <stdio.h>
#include <string.h>

// Reads a line of text from the standard input and stores it in the specified buffer.
// Returns the length of the line, or -1 if an error occurred.
int get_line(char *buffer, int size) {
    int c, i = 0;
    while ((c = getchar()) != '\n' && c != EOF && i < size - 1) {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    return c == EOF ? -1 : i;
}

// Finds the first occurrence of the specified character in the specified string.
// Returns the index of the character, or -1 if the character is not found.
int find_char(const char *string, char c) {
    for (int i = 0; string[i] != '\0'; i++) {
        if (string[i] == c) {
            return i;
        }
    }
    return -1;
}

// Reverses the specified string.
void reverse_string(char *string) {
    int length = strlen(string);
    for (int i = 0; i < length / 2; i++) {
        char temp = string[i];
        string[i] = string[length - i - 1];
        string[length - i - 1] = temp;
    }
}

// Main function.
int main() {
    char buffer[1024];
    int length;

    // Read a line of text from the standard input.
    length = get_line(buffer, sizeof(buffer));
    if (length == -1) {
        return 1;
    }

    // Find the first occurrence of the character 'e' in the line of text.
    int index = find_char(buffer, 'e');
    if (index == -1) {
        printf("The character 'e' was not found in the line of text.\n");
        return 1;
    }

    // Reverse the string from the first occurrence of the character 'e' to the end of the line.
    reverse_string(buffer + index);

    // Print the reversed string to the standard output.
    printf("%s\n", buffer);

    return 0;
}