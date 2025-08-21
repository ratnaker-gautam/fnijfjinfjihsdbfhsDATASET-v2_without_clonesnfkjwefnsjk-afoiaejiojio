//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100 

// Function to check if a given string is a palindrome
int is_palindrome(char str[]) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Ignore spaces, punctuation, and make it case insensitive
        while (left < right && (!isalnum(str[left]))) {
            left++;
        }
        while (left < right && (!isalnum(str[right]))) {
            right--;
        }

        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

void adorn_with_title(char *title) {
    printf("\n*** %s ***\n", title);
    printf("May this humble program serve thee well in thy noble quest!\n");
    printf("====================================\n");
}

int main() {
    char phrase[MAX_LENGTH];

    adorn_with_title("The Noble Palindrome Checker");

    printf("Pray tell, what phrase dost thou wish to check for palindromic beauty?\n");
    fgets(phrase, sizeof(phrase), stdin);

    // Remove the newline character if it exists
    size_t len = strlen(phrase);
    if (len > 0 && phrase[len - 1] == '\n') {
        phrase[len - 1] = '\0';
    }

    int result = is_palindrome(phrase);

    printf("\nResult of thine inquiry: ");
    if (result) {
        printf("Verily! \"%s\" is a palindrome!\n", phrase);
    } else {
        printf("Alas! \"%s\" is not a palindrome!\n", phrase);
    }

    // Display further inquisition
    char continue_check;
    do {
        printf("\nWouldst thou like to check another phrase? (Y/N): ");
        continue_check = getchar();
        getchar(); // To consume the newline character

        if (tolower(continue_check) == 'y') {
            printf("\nEnter another phrase: ");
            fgets(phrase, sizeof(phrase), stdin);

            // Remove the newline character if it exists
            len = strlen(phrase);
            if (len > 0 && phrase[len - 1] == '\n') {
                phrase[len - 1] = '\0';
            }

            result = is_palindrome(phrase);

            printf("\nResult of thine inquiry: ");
            if (result) {
                printf("Verily! \"%s\" is a palindrome!\n", phrase);
            } else {
                printf("Alas! \"%s\" is not a palindrome!\n", phrase);
            }
        }

    } while (tolower(continue_check) == 'y');

    printf("\nFarewell, noble user! May thy days be filled with joy!\n");
    return 0;
}