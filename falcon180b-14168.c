//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100

char *string_to_lower(char *string) {
    int i = 0;
    while (string[i]) {
        string[i] = tolower(string[i]);
        i++;
    }
    return string;
}

int string_compare(char *string1, char *string2) {
    int i = 0;
    while (string1[i] && string2[i]) {
        if (string1[i]!= string2[i]) {
            return 0;
        }
        i++;
    }
    if (string1[i] || string2[i]) {
        return 0;
    }
    return 1;
}

int main() {
    char input_string[MAX_STRING_LENGTH];
    char search_string[MAX_STRING_LENGTH];
    char *token;
    int found = 0;

    printf("Enter a string: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);
    input_string[strcspn(input_string, "\n")] = '\0';

    printf("Enter a search string: ");
    fgets(search_string, MAX_STRING_LENGTH, stdin);
    search_string[strcspn(search_string, "\n")] = '\0';

    string_to_lower(input_string);
    string_to_lower(search_string);

    token = strtok(input_string, " ");
    while (token!= NULL) {
        if (string_compare(token, search_string)) {
            found = 1;
            break;
        }
        token = strtok(NULL, " ");
    }

    if (found) {
        printf("The search string was found in the input string.\n");
    } else {
        printf("The search string was not found in the input string.\n");
    }

    return 0;
}