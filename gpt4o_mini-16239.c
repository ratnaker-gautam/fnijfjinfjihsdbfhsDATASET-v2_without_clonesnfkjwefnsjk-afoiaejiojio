//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// A function to imitate a cat typing on a keyboard
void catTypes(char* input, char* output) {
    while (*input) {
        if (*input == ' ') {
            strcat(output, " MEOW ");
        } else {
            strncat(output, input, 1);
        }
        input++;
    }
}

// Function to reverse a string with some humor
void reverseWithoutWreckingMyMind(char* str) {
    int n = strlen(str);
    int i = 0;
    while (i < n / 2) {
        if (str[i] == ' ') {
            i++;
            continue;
        }
        // Swap only non-space characters
        if (str[n - 1 - i] != ' ') {
            char temp = str[i];
            str[i] = str[n - 1 - i];
            str[n - 1 - i] = temp;
            i++;
        } else {
            n--;
        }
    }
}

// A function to add pleasantries to our strings like a polite robot
void addPleasantries(char* str) {
    char* greeting = "Oh, hello there! ";
    char* farewell = " Have a great day!";
    
    // Adding greeting at the start
    char* newStr = (char*)malloc(strlen(str) + strlen(greeting) + strlen(farewell) + 1);
    strcpy(newStr, greeting);
    strcat(newStr, str);
    strcat(newStr, farewell);
    
    strcpy(str, newStr);
    free(newStr);
}

// A function to count vowels while making them wear funny hats (just for fun!)
int countVowels(char* str) {
    int count = 0;
    char* hats[] = {"🎩", "🧢", "👒", "🎓", "🪖"};
    for (int i = 0; str[i]; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u' ||
            str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
            printf("%c is wearing a %s\n", str[i], hats[count % 5]);
            count++;
        }
    }
    return count;
}

int main() {
    char str[256];
    char modifiedStr[1024] = "";

    printf("Enter a string (up to 255 characters): ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';  // Remove newline character

    printf("You entered: \"%s\"\n", str);

    // Imitating a cat typing on a keyboard
    catTypes(str, modifiedStr);
    printf("Cat typed: \"%s\"\n", modifiedStr);

    // Reversing the string with a comedic approach
    reverseWithoutWreckingMyMind(modifiedStr);
    printf("Reversed (without wrecking my mind): \"%s\"\n", modifiedStr);

    // Adding pleasantries
    addPleasantries(modifiedStr);
    printf("With pleasantries: \"%s\"\n", modifiedStr);

    // Counting vowels with funny hats
    int vowelsCount = countVowels(str);
    printf("Total vowels (with funny hats on): %d\n", vowelsCount);

    // Final laugh
    printf("Let's all have a laugh and call it a day!\n");

    return 0;
}