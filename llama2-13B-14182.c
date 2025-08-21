//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define BRAVE_STRlen 100
#define BRAVE_STRMAX 1000

void brave_str_example(void);

int main(void)
{
    brave_str_example();
    return 0;
}

void brave_str_example(void)
{
    // Generate a brave string
    char brave_str[BRAVE_STRlen] = "";
    srand(time(NULL));
    for (int i = 0; i < BRAVE_STRlen; i++) {
        brave_str[i] = 'a' + (rand() % 26);
    }

    // Print the brave string
    printf("Brave string: %s\n", brave_str);

    // Modify the brave string
    brave_str[0] = 'B';
    brave_str[BRAVE_STRlen - 1] = 'E';

    // Print the modified brave string
    printf("Modified brave string: %s\n", brave_str);

    // Find the first occurrence of "E" in the brave string
    int index = 0;
    for (int i = 0; i < BRAVE_STRlen; i++) {
        if (brave_str[i] == 'E') {
            index = i;
            break;
        }
    }

    // Replace the first occurrence of "E" with "!"
    brave_str[index] = '!';

    // Print the modified brave string again
    printf("Modified brave string again: %s\n", brave_str);

    // Check if the brave string is a palindrome
    for (int i = 0; i < BRAVE_STRlen; i++) {
        if (brave_str[i] != brave_str[BRAVE_STRlen - i - 1]) {
            printf("Brave string is not a palindrome\n");
            return;
        }
    }

    printf("Brave string is a palindrome\n");
}