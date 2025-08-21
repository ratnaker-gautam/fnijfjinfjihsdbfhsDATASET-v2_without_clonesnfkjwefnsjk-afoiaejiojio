//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

char* str_to_lower(char *str) {
    char *p = str;
    while (*p) {
        *p = tolower(*p);
        p++;
    }
    return str;
}

int is_palindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Ignore non-alphanumeric characters
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        while (left < right && !isalnum(str[right])) {
            right--;
        }

        // Compare characters
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It's a palindrome
}

void display_story() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two star-crossed lovers, a tale unseen.\n");
    printf("From ancient grudge break to new mutiny,\n");
    printf("A bloody feud, and thus, ensues the tragedy.\n\n");
    
    printf("Oh Romeo, fair youth of Montague's line,\n");
    printf("Thou art the heart that makes my world align.\n");
    printf("And Juliet, sweet rose of Capulet's grace,\n");
    printf("In this tangled web, we find our place.\n\n");
    
    printf("Yet in this time of woe and bitter strife,\n");
    printf("Let us seek solace in the pulse of life.\n");
    printf("For what is love if not a circle whole,\n");
    printf("A palindromic dance within the soul.\n\n");
    
    printf("Thus, dear seeker, I pose a query,\n");
    printf("A challenge clad in verse and merry.\n");
    printf("Bring forth thy words, let them come alive,\n");
    printf("In the name of love, let the spirits thrive!\n");
}

int main() {
    char phrase[256];

    // Introducing the tale
    display_story();
    
    // Asking the user for a phrase
    printf("\nEnter a phrase to determine if it is a palindrome: ");
    fgets(phrase, sizeof(phrase), stdin);
    
    // Removing the newline character from the string
    phrase[strcspn(phrase, "\n")] = 0;
    
    // Transform the phrase to lowercase to maintain consistency
    str_to_lower(phrase);

    // Checking for palindrome
    if (is_palindrome(phrase)) {
        printf("\nOh sweet Juliet! Thy words are a palindrome!\n");
        printf("For in the echoes of thy utterance, love doth reflect!\n");
    } else {
        printf("\nAlas, dear Romeo, thy words are not a palindrome.\n");
        printf("A tale untold, a journey unfulfilled through the night!\n");
    }

    return 0;
}