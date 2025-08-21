//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

int main(int argc, char *argv[]) {
    char input[1000]; // buffer to store input
    int i, j, k, len; // counters
    int hex = 0; // flag to indicate hexadecimal input
    int oct = 0; // flag to indicate octal input
    int dec = 0; // flag to indicate decimal input
    int bin = 0; // flag to indicate binary input
    int base = 10; // default base is 10
    int num = 0; // number to be converted
    int rem = 0; // remainder during conversion
    char *endptr = NULL; // pointer to the end of the input string
    char *ptr; // pointer to traverse the input string
    char *result; // pointer to store the result string
    char *temp; // temporary pointer to store the result string

    // prompt the user to enter a number
    printf("Enter a number: ");
    fgets(input, 1000, stdin);

    // remove the newline character from the input string
    input[strcspn(input, "\n")] = '\0';

    // check if the input string is empty
    if (strlen(input) == 0) {
        printf("Error: Empty input\n");
        return 1;
    }

    // check if the input string contains only whitespace characters
    if (strspn(input, " \t\n\r\f\v") == strlen(input)) {
        printf("Error: Empty input\n");
        return 1;
    }

    // traverse the input string to check the base
    for (i = 0; input[i]!= '\0'; i++) {
        if (isdigit(input[i])) {
            dec = 1;
        } else if (input[i] == '0' && (i == 0 ||!isdigit(input[i - 1]))) {
            oct = 1;
        } else if (isxdigit(input[i])) {
            hex = 1;
        } else if (input[i] == '0' && (i == 0 ||!isxdigit(input[i - 1]))) {
            bin = 1;
        }
    }

    // check if the input string is a valid number
    if (!dec &&!oct &&!hex &&!bin) {
        printf("Error: Invalid input\n");
        return 1;
    }

    // convert the input string to an integer
    num = strtol(input, &endptr, base);

    // check if the conversion was successful
    if (endptr == NULL || *endptr!= '\0') {
        printf("Error: Invalid input\n");
        return 1;
    }

    // convert the integer to other bases
    if (hex) {
        sprintf(result, "0x%X", num);
    } else if (oct) {
        sprintf(result, "%o", num);
    } else if (bin) {
        sprintf(result, "%b", num);
    } else {
        sprintf(result, "%d", num);
    }

    // print the result
    printf("Result: %s\n", result);

    return 0;
}