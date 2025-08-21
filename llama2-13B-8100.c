//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_ERR_LEN 256
#define ERR_BUFFER "Error: %s\n"

int main() {
    // Define some functions with potential error cases
    int add(int a, int b) {
        if (a < 0 || b < 0) {
            return -1; // Return error code
        }
        return a + b;
    }

    int sub(int a, int b) {
        if (a < 0 || b < 0) {
            return -2; // Return error code
        }
        return a - b;
    }

    int mul(int a, int b) {
        if (a < 0 || b < 0) {
            return -3; // Return error code
        }
        return a * b;
    }

    // Call the functions with invalid inputs
    int result = add(-1, 2);
    if (result == -1) {
        printf("add() returned error code %d\n", result);
    }

    result = sub(2, -1);
    if (result == -2) {
        printf("sub() returned error code %d\n", result);
    }

    result = mul(0, 0);
    if (result == -3) {
        printf("mul() returned error code %d\n", result);
    }

    // Handle errors with custom error messages
    if (result == -1) {
        printf("Error: invalid input %d\n", -1);
    } else if (result == -2) {
        printf("Error: invalid input %d\n", 2);
    } else if (result == -3) {
        printf("Error: division by zero\n");
    }

    return 0;
}