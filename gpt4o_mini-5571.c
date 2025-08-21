//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: excited
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void toLowercase(char *str);
int isPalindrome(char *str);
void promptUserInput();

int main() {
    printf("🎉 Welcome to the Exciting Palindrome Checker! 🎉\n");
    printf("Let's find out if your string is a palindrome!\n\n");
    
    promptUserInput();

    printf("\nThank you for using the Palindrome Checker! Come back soon! 🌟\n");
    return 0;
}

// Function to convert a string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Skip non-alphanumeric characters
        while (left < right && !isalnum(str[left])) left++;
        while (left < right && !isalnum(str[right])) right--;

        // If characters don't match, it's not a palindrome
        if (str[left] != str[right]) {
            return 0; // False
        }
        
        left++;
        right--;
    }

    return 1; // True
}

// Function to prompt user to input string and check palindrome
void promptUserInput() {
    char input[256];

    printf("🔍 Enter a string to check whether it's a palindrome: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    // Convert input string to lowercase
    toLowercase(input);

    // Check if the input string is a palindrome
    if (isPalindrome(input)) {
        printf("🎉 Hurray! \"%s\" is a palindrome! 🎉\n", input);
    } else {
        printf("🚫 Oops! \"%s\" is not a palindrome. 🚫\n", input);
    }
}

// --------------------------- Additional Features -------------------------------
// 🎈 Fun Fact Generator for Palindromes! 🎈
void palindromeFunFacts() {
    printf("\n🤩 Fun Facts about Palindromes: 🤩\n");
    printf("1. The longest single-word palindrome in English is \"tattarrattat\" (a sound an Englishman might make when knocking at the door).\n");
    printf("2. The word \"palindrome\" is itself not a palindrome, but \"deified\", \"civic\", and \"level\" are!\n");
    printf("3. Palindromes appear in languages around the world!\n");
    printf("4. Some famous palindromes: \"A man, a plan, a canal, Panama!\" and \"Madam, I'm Adam!\"\n");
}

// 🎊 Call fun facts display after checking
void celebration() {
    printf("\n🎆 You've just celebrated palindromes! 🎆\n");
    palindromeFunFacts();
    printf("🎉 Let's create more magic with words! 🎉\n");
}

// Extend functionalities
void additionalUserPrompts() {
    char choice;

    printf("Would you like to see some fun facts about palindromes? (y/n): ");
    scanf(" %c", &choice);
    
    if (choice == 'y' || choice == 'Y') {
        celebration();
    } else {
        printf("No worries! Feel free to check another string!\n");
    }
}

void promptUserInputExtended() {
    promptUserInput();
    additionalUserPrompts();
}