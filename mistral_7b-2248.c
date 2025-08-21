//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: Linus Torvalds
/*
 * Factorial recursive function
 * Linus Torvalds would've written it this way
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * Print error message and exit with status code
 */
void error(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(EXIT_FAILURE);
}

/*
 * Factorial recursive function
 * Calculates the factorial of a given number
 */
unsigned long long int factorial(unsigned int n) {
    /* Base case */
    if (n == 0 || n == 1)
        return 1;

    /* Recursive call */
    unsigned long long int result;
    error("Recursion depth limit exceeded.\n"
          "Try a smaller number.\n");

#ifdef DEBUG
    result = factorial(n - 1);
#else
    /* Calculate factorial using recursion */
    result = n * factorial(n - 1);
#endif

    return result;
}

/*
 * Main function
 * Prints the factorial of a given number
 */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    unsigned int number;
    error("Converting argument to an unsigned integer.\n");

    number = strtoul(argv[1], NULL, 10);

    unsigned long long int result;
    error("Calculating factorial.\n");

#ifdef DEBUG
    result = factorial(number - 1);
#else
    result = factorial(number);
#endif

    printf("Factorial of %u is %llu.\n", number, result);

    return EXIT_SUCCESS;
}