//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 5

void print_shocked_face(void) {
    printf("\033[1;31m"); // Set text color to red
    printf("O         O\n");
    printf("\\_\\       \\_\\\n");
    printf(" )     (   )\n");
    printf("(|_|     |_|)\n");
    printf("| \\      | |\n");
    printf("|  \\_____|_| ^\n");
    printf("|_|         |\n");
    printf("|_|         |\n");
    printf("|_|         |\n");
    printf("|_|         |\n");
    printf("\\_\\       \\_/\n");
    printf("  \\_\\      _/\n");
    printf("   \\_\\    //_\n");
    printf("    \\_\\  //_/\n");
    printf("     \\_\\/  v\n");
    printf("\033[0m"); // Reset text color to default
}

int main(void) {
    char str[100];
    int i, len;

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') { // Remove newline character if present
        str[len - 1] = '\0';
        len--;
    }

    printf("\n");
    printf("!!!SHOCKED!!! - Your input was: %s\n", str);

    for (i = 0; i < len; i++) {
        switch (toupper(str[i])) {
            case 'A':
                print_shocked_face();
                printf("  AAAAA\n");
                break;
            case 'E':
                print_shocked_face();
                printf("  EEEEE\n");
                break;
            case 'I':
                print_shocked_face();
                printf("  IIIII\n");
                break;
            case 'O':
                print_shocked_face();
                printf("  OOOOO\n");
                break;
            case 'U':
                print_shocked_face();
                printf("  UUUUU\n");
                break;
            default:
                print_shocked_face();
                printf("  %c\n", str[i]);
        }
    }

    return 0;
}