//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

// This program is a surrealist interpretation of a C syntax parser
// It takes input from the user in the form of C code and outputs
// a surrealist version of the same code, with added abstractions
// and non-sensical elements.

int main() {
    char input[1000]; // buffer to hold user input
    int i = 0; // index for reading input
    int j = 0; // index for writing output
    char c; // temporary character variable
    int count = 0; // counter for number of lines printed
    int surreal_count = 0; // counter for number of surreal lines printed

    // prompt user for input
    printf("Enter C code to be parsed:\n");
    fgets(input, 1000, stdin);

    // remove trailing newline character from input
    input[strcspn(input, "\n")] = '\0';

    // loop through input and print surreal version of each line
    while (input[i]!= '\0') {
        c = input[i];
        if (c == '\n') { // if end of line, increment line counter
            count++;
        }
        if (count % 5 == 0) { // every 5 lines, print a surreal line
            surreal_count++;
            printf("\nSurreal line %d:\n", surreal_count);
            for (int k = 0; k < 50; k++) {
                printf("~");
            }
        }
        if (c!= '\n') { // if not end of line, print surreal version of character
            switch (c) {
                case 'i':
                    printf("imaginary");
                    break;
                case 'f':
                    printf("floating");
                    break;
                case 'c':
                    printf("crystal");
                    break;
                case's':
                    printf("shimmering");
                    break;
                case 'p':
                    printf("psychedelic");
                    break;
                case 'b':
                    printf("bizarre");
                    break;
                case 'a':
                    printf("abstract");
                    break;
                case 'n':
                    printf("nonsensical");
                    break;
                default:
                    printf("%c", c);
                    break;
            }
        }
        i++;
        j++;
    }

    return 0;
}