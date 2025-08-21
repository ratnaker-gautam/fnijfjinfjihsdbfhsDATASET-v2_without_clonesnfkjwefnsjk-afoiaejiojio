//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define NUM_BOOKS 100

char scroll[NUM_BOOKS][MAX_NAME_LENGTH];
char clean_name[MAX_NAME_LENGTH];
char temp;
int i, j, k;

void restore_name(char name[]) {
    for (i = 0; name[i] != '\0'; i++) {
        if (isalpha(name[i])) {
            clean_name[k++] = tolower(name[i]);
        }
        else if (name[i] == ' ') {
            clean_name[k++] = ' ';
            k++; // add space for next name character
        }
    }
    clean_name[k] = '\0';
}

void find_matching_name(char name[]) {
    for (i = 0; i < NUM_BOOKS; i++) {
        if (strcmp(scroll[i], name) == 0) {
            printf("Book '%s' found at position %d.\n", name, i + 1);
            return;
        }
    }

    printf("Book '%s' not found.\n", name);
}

int main() {
    printf("Welcome, brave knight, to the Knowledge Keep!\n");
    printf("Your quest is to restore the names of the ancient books on the Scroll of Eldoria.\n");

    // Initialize the scroll with some blurred and erased names
    strcpy(scroll[0], "Ancient Tales of ");
    strcpy(scroll[1], "Knights and Mag");
    strcpy(scroll[2], "The Mysteries of ");
    strcpy(scroll[3], "The Elements");
    strcpy(scroll[4], "The Histories of ");

    // Restore the names of the books using your magic strings
    for (i = 0; i < NUM_BOOKS; i++) {
        restore_name(scroll[i]);
        printf("Restored name of book %d: '%s'\n", i + 1, scroll[i]);
    }

    // Test the restored names against the original names
    for (i = 0; i < NUM_BOOKS; i++) {
        printf("Enter the restored name of book %d: ", i + 1);
        scanf("%s", clean_name);
        find_matching_name(clean_name);
    }

    printf("Your quest is complete, brave knight! The Scroll of Eldoria is restored.\n");

    return 0;
}