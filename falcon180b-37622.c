//Falcon-180B DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>

/* define the maximum length of an input string */
#define MAX_STRING_LEN 100

/* function prototypes */
void get_string(char *str);
int is_valid_input(char *str);
void print_error_message(char *message);

int main() {
    char input_string[MAX_STRING_LEN];
    int valid_input = 0;

    /* initialize the input string */
    strcpy(input_string, "");

    /* prompt the user for input */
    printf("Please enter a string (maximum %d characters):\n", MAX_STRING_LEN - 1);

    /* get the input string from the user */
    get_string(input_string);

    /* validate the input string */
    valid_input = is_valid_input(input_string);

    /* print the result */
    if (valid_input) {
        printf("Valid input.\n");
    } else {
        printf("Invalid input.\n");
    }

    return 0;
}

/* get a string from the user */
void get_string(char *str) {
    char ch;
    int i = 0;

    /* prompt the user for input */
    printf("Enter a string: ");

    /* read each character from the user */
    while ((ch = getchar())!= '\n') {
        /* check for maximum string length */
        if (i >= MAX_STRING_LEN - 1) {
            printf("Error: input string is too long.\n");
            exit(1);
        }
        /* add the character to the string */
        str[i++] = ch;
    }
    /* add a null terminator to the string */
    str[i] = '\0';
}

/* check if the input string is valid */
int is_valid_input(char *str) {
    /* check for empty string */
    if (strlen(str) == 0) {
        print_error_message("Input string is empty.");
        return 0;
    }
    /* check for special characters */
    if (strpbrk(str, "!@#$%^&*()_+-=[]{}|;:,.<>?")!= NULL) {
        print_error_message("Input string contains invalid characters.");
        return 0;
    }
    /* input string is valid */
    return 1;
}

/* print an error message */
void print_error_message(char *message) {
    printf("Error: %s\n", message);
}