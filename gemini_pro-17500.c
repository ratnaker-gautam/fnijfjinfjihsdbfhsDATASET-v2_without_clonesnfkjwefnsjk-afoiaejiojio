//GEMINI-pro DATASET v1.0 Category: File handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A heartfelt thank-you function
void expressGratitude(char *name) {
    FILE *fp;
    char gratitudeMessage[100];

    // Open a file to write the gratitude message
    fp = fopen("gratitude.txt", "w");
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        exit(1);
    }

    // Compose the gratitude message
    sprintf(gratitudeMessage, "Dear %s,\n\nThank you for all that you do. Your kindness and support mean the world to me.\n\nWith sincerest gratitude,\n%s", name, "Your Secret Admirer");

    // Write the message to the file
    fputs(gratitudeMessage, fp);

    // Close the file
    fclose(fp);

    printf("Thank you message written to file: gratitude.txt\n");
}

// A heartfelt appreciation function
void expressAppreciation(char *name) {
    FILE *fp;
    char appreciationMessage[100];

    // Open a file to write the appreciation message
    fp = fopen("appreciation.txt", "w");
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        exit(1);
    }

    // Compose the appreciation message
    sprintf(appreciationMessage, "To %s,\n\nI am so grateful for your presence in my life. Your friendship and guidance have been invaluable to me.\n\nWith deepest appreciation,\n%s", name, "Your Eternal Admirer");

    // Write the message to the file
    fputs(appreciationMessage, fp);

    // Close the file
    fclose(fp);

    printf("Appreciation message written to file: appreciation.txt\n");
}

// A heartfelt admiration function
void expressAdmiration(char *name) {
    FILE *fp;
    char admirationMessage[100];

    // Open a file to write the admiration message
    fp = fopen("admiration.txt", "w");
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        exit(1);
    }

    // Compose the admiration message
    sprintf(admirationMessage, "Oh, %s,\n\nYour brilliance and talent inspire me. Your unwavering determination and passion are a constant source of motivation.\n\nWith heartfelt admiration,\n%s", name, "Your Secret Admirer");

    // Write the message to the file
    fputs(admirationMessage, fp);

    // Close the file
    fclose(fp);

    printf("Admiration message written to file: admiration.txt\n");
}

int main(int argc, char *argv[]) {
    // Check if a name was provided
    if (argc < 2) {
        printf("Please provide a name to express your gratitude to.\n");
        return 1;
    }

    // Express gratitude, appreciation, and admiration
    expressGratitude(argv[1]);
    expressAppreciation(argv[1]);
    expressAdmiration(argv[1]);

    return 0;
}