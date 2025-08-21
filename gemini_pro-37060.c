//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: excited
#include <stdio.h>
#include <string.h>

int main() {
    // Declare an array of characters to hold the string
    char str[] = "Hello, world!";

    // Let's print the original string in all its glory!
    printf("Behold, the untouched masterpiece: \"%s\"\n", str);

    // Time to put on our editing gloves and make some magic!

    // Let's swap every 'l' with an 'x' like it's nobody's business!
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == 'l') {
            str[i] = 'x';
        }
    }

    // Let's show off our new and improved string with pride!
    printf("Ta-da! Our transformed beauty: \"%s\"\n", str);

    // But wait, there's more! Let's count the number of vowels in our string.
    int vowelCount = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
            c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') {
            vowelCount++;
        }
    }

    // Let's announce our vowel count with flair!
    printf("Drumroll please! Our string contains %d vowels.\n", vowelCount);

    // And now, the grand finale! Let's check if our string is a palindrome!
    int len = strlen(str);
    int isPalindrome = 1;
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            isPalindrome = 0;
            break;
        }
    }

    // Let's reveal the verdict with suspense!
    if (isPalindrome) {
        printf("Huzzah! Our string is a palindrome!\n");
    } else {
        printf("Alas, our string is not a palindrome.\n");
    }

    return 0;
}