//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>

// Function to reverse a string
void reverse(char* str) {
    int len = strlen(str);
    char* start = str;
    char* end = str + len - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Function to count the number of vowels in a string
int count_vowels(char* str) {
    int count = 0;
    while (*str) {
        if (*str == 'a' || *str == 'e' || *str == 'i' || *str == 'o' || *str == 'u') {
            count++;
        }
        str++;
    }
    return count;
}

// Function to remove all vowels from a string
void remove_vowels(char* str) {
    int len = strlen(str);
    char* start = str;
    char* end = str + len - 1;
    while (start < end) {
        if (*start == 'a' || *start == 'e' || *start == 'i' || *start == 'o' || *start == 'u') {
            memmove(start, start + 1, end - start);
            len--;
        }
        start++;
    }
    str[len] = '\0';
}

// Function to replace all vowels with a given character
void replace_vowels(char* str, char ch) {
    int len = strlen(str);
    char* start = str;
    char* end = str + len - 1;
    while (start < end) {
        if (*start == 'a' || *start == 'e' || *start == 'i' || *start == 'o' || *start == 'u') {
            *start = ch;
        }
        start++;
    }
}

int main() {
    char str1[100] = "Hello, World!";
    reverse(str1);
    printf("Reversed string: %s\n", str1);

    char str2[100] = "This is a string with vowels.";
    int vowel_count = count_vowels(str2);
    printf("Number of vowels in the string: %d\n", vowel_count);

    remove_vowels(str2);
    printf("String without vowels: %s\n", str2);

    replace_vowels(str2, '*');
    printf("String with vowels replaced by *: %s\n", str2);

    return 0;
}