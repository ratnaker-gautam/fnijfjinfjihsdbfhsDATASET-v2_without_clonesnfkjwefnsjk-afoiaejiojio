//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000000 // Maximum size of the Ebook

typedef struct {
    char title[100];
    char author[100];
    char content[MAX_SIZE];
} Ebook;

int main() {
    Ebook ebook;
    FILE *fp;
    int choice, i;

    // Open the Ebook file
    fp = fopen("ebook.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open Ebook file.\n");
        return 1;
    }

    // Read the Ebook data from the file
    fscanf(fp, "%s %s %[^\n]", ebook.title, ebook.author, ebook.content);

    // Close the Ebook file
    fclose(fp);

    // Display the Ebook information
    printf("\nEbook Information:\n");
    printf("Title: %s\n", ebook.title);
    printf("Author: %s\n", ebook.author);

    // Display the Ebook content
    printf("\nEbook Content:\n");
    for (i = 0; i < strlen(ebook.content); i++) {
        printf("%c", ebook.content[i]);
    }

    // Ask the user for a choice
    printf("\n\nEnter your choice:\n1. Read the Ebook\n2. Exit\n");
    scanf("%d", &choice);

    // Read the Ebook
    if (choice == 1) {
        char ch;
        int j = 0;

        // Display the Ebook one page at a time
        while (ebook.content[j]!= '\0') {
            // Display a page of the Ebook
            for (i = 0; i < 25; i++) {
                ch = ebook.content[j];
                printf("%c", ch);
                j++;
            }
            printf("\n");
        }
    }

    // Exit the program
    return 0;
}