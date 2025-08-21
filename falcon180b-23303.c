//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char *p;
    int i, j, k;
    char name1[MAX_LENGTH], name2[MAX_LENGTH];
    char surname1[MAX_LENGTH], surname2[MAX_LENGTH];
    char message[MAX_LENGTH];
    char vowels[] = "aeiouAEIOU";

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    p = input;

    while (*p!= '\0') {
        if (isalpha(*p)) {
            if (isupper(*p)) {
                *p = tolower(*p);
            }
            if (strchr(vowels, *p)) {
                *p = '*';
            }
        }
        p++;
    }

    printf("Modified string: %s\n", input);

    strcpy(name1, "Romeo");
    strcpy(surname1, "Montague");
    strcpy(name2, "Juliet");
    strcpy(surname2, "Capulet");

    strcat(name1, " ");
    strcat(name1, surname1);
    strcat(name1, ", I love thee with all my heart.");

    strcat(name2, " ");
    strcat(name2, surname2);
    strcat(name2, ", my heart doth yearn for thee.");

    strcat(message, name1);
    strcat(message, "\n");
    strcat(message, name2);

    printf("Message: %s", message);

    return 0;
}