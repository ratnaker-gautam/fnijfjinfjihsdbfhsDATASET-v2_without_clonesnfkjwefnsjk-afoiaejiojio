//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void process_file(char *filename) {
    FILE *fp;
    char ch;
    int count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Unable to open file %s\n", filename);
        return;
    }

    while ((ch = fgetc(fp)) != EOF) {
        if (isalpha(ch)) {
            ch = tolower(ch);
            if (ch == 'c') {
                count++;
            }
        }
    }

    fclose(fp);
    printf("The letter 'C' appears %d times in the file %s.\n", count, filename);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_file(argv[1]);
    return 0;
}

// Sherlock Holmes style comments

/* A mysterious text file 'the_adventure_of_the_missing_letter.txt' has been found
   with an unusual behavior. The file is expected to contain a certain letter 'C'
   which is missing. Our task is to find the frequency of occurrence of the letter 'C'
   in this unknown text file using the Elementary, Watson! method.
*/

/* The process_file() function takes the filename as an argument and opens the file
   using the fopen() function. If the file is not found, an error message is displayed
   and the function returns.
*/

/* The while loop reads each character from the file one by one using the fgetc()
   function. If the character is an alphabet, it is converted to lowercase using
   the tolower() function and checked for the letter 'c'. If it matches, the count
   variable is incremented.
*/

/* The main() function checks for the correct number of arguments and calls the
   process_file() function with the filename as an argument.
*/