//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char str[100];
    printf("Enter a string: ");
    scanf("%s", str);

    int len = strlen(str);

    // Reversing the string
    char rev_str[len + 1];
    strcpy(rev_str, str);
    for (int i = 0; i < len; i++) {
        rev_str[i] = tolower(rev_str[i]);
    }
    printf("\nReversed string: %s", rev_str);

    // Counting the number of vowels
    int count = 0;
    for (int i = 0; i < len; i++) {
        if (tolower(str[i]) == 'a' || tolower(str[i]) == 'e' || tolower(str[i]) == 'i' || tolower(str[i]) == 'o' || tolower(str[i]) == 'u') {
            count++;
        }
    }
    printf("\nNumber of vowels: %d", count);

    // Converting to uppercase
    char upper_str[len + 1];
    strcpy(upper_str, str);
    for (int i = 0; i < len; i++) {
        upper_str[i] = toupper(upper_str[i]);
    }
    printf("\nString in uppercase: %s", upper_str);

    // Replacing a substring
    char new_str[len + 1];
    strcpy(new_str, str);
    printf("\nEnter the substring to replace: ");
    scanf("%s", new_str);
    printf("Enter the replacement substring: ");
    scanf("%s", new_str);
    str_replace(str, new_str, new_str);
    printf("\nNew string: %s", str);

    return 0;
}

void str_replace(char* str, char* old_sub, char* new_sub) {
    int len = strlen(str);
    int old_len = strlen(old_sub);
    int new_len = strlen(new_sub);
    char temp[len + 1];
    strcpy(temp, str);
    int j = 0;
    for (int i = 0; i <= len - old_len; i++) {
        if (strncmp(temp + i, old_sub, old_len) == 0) {
            strcpy(temp + i, new_sub);
            j = new_len;
        }
    }
    strcpy(str, temp);
}