//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEN 1024

// Declare a function to print a string with different colors
void print_colored_string(const char *str) {
    int i, j;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == 'A' || str[i] == 'a') {
            printf("%c", 30); // 30 is the ASCII code for "A"
        } else if (str[i] == 'B' || str[i] == 'b') {
            printf("%c", 42); // 42 is the ASCII code for "B"
        } else {
            printf("%c", str[i]);
        }
    }
}

int main() {
    // Declare a string to store the input
    char str[MAX_LEN];

    // Ask the user for input
    printf("Enter a string: ");
    fgets(str, MAX_LEN, stdin);

    // Print the input with different colors
    print_colored_string(str);

    // Now, let's play a game with the input string!
    int num_swaps = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == 'A' || str[i] == 'a') {
            // Swap the 'A' with a random letter
            int j = rand() % 26;
            char temp = str[i];
            str[i] = (char)('A' + j);
            str[j] = temp;
            num_swaps++;
        }
    }

    // Print the modified string
    printf("After %d swaps, the string is: %s\n", num_swaps, str);

    return 0;
}