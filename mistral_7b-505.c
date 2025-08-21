//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MIN_LEN 1

void reverse(char *str, int start, int end) {
    char temp;
    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int check_palindrome(const char *str) {
    int len = strlen(str);
    if (len < MIN_LEN) {
        printf("Palindromes need more than %d characters, silly! Come back when you're ready!\n", MIN_LEN);
        return -1;
    }

    int left = 0;
    int right = len - 1;

    while (left < right) {
        if (tolower(str[left]) != tolower(str[right])) {
            printf("Nope, not a palindrome! Left side said: %c, Right side said: %c. They don't match! :(\n", str[left], str[right]);
            return 0;
        }
        left++;
        right--;
    }

    printf("Ha! Caught you trying to check a palindrome! It's true! :D\n");
    return 1;
}

int main() {
    char input[1024];
    printf("Hey there, enter a potential palindrome below! Don't worry, I won't tell anyone, I promise!\n");
    fgets(input, sizeof(input), stdin);

    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    int result = check_palindrome(input);

    if (result == 1) {
        printf("Wow, you've got a palindrome there! I'm impressed! Let's give it a round of applause! 👏👏👏\n");
    } else {
        printf("I'm sorry, that's not a palindrome. Maybe next time! :(\n");
    }

    reverse(input, 0, strlen(input) - 1); // Reverse the input string for fun

    printf("But wait, here's a little surprise for you! Your palindrome (or not) spelled backwards is: %s\n", input);

    return 0;
}