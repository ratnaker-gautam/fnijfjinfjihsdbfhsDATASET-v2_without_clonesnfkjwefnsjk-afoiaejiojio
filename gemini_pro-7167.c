//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

// Let's define some custom error codes to keep things spicy!
typedef enum {
    ERR_NO_CHILL = 1,
    ERR_TOO_LIT,
    ERR_NOT_ENOUGH_SWAG
} ErrorCodes;

// Our trusty friend - the error handler!
int handle_error(ErrorCodes error) {
    switch (error) {
        case ERR_NO_CHILL:
            printf("Yo, you need to chill! Error code: %d\n", error);
            return -1;
        case ERR_TOO_LIT:
            printf("Whoa, party too hard! Error code: %d\n", error);
            return -2;
        case ERR_NOT_ENOUGH_SWAG:
            printf("Yo, you gotta step up your game! Error code: %d\n", error);
            return -3;
        default:
            printf("Uh-oh, we got a mystery error on our hands! Error code: %d\n", error);
            return -4;
    }
}

// Let's put our error handler to the test!
int main() {
    // Time to open a file, but let's pretend we're feeling rebellious and don't check if it exists!
    FILE *file = fopen("secret_recipe.txt", "r");

    // Oops, looks like we forgot to check if the file opened successfully!
    if (file == NULL) {
        int error = handle_error(ERR_NO_CHILL);
        if (error) {
            printf("Houston, we have a problem! Error code: %d\n", error);
            return error;
        }
    }

    // Let's pretend we're reading a super secret recipe from the file...
    char recipe[1024];
    if (fgets(recipe, sizeof(recipe), file) == NULL) {
        int error = handle_error(ERR_NOT_ENOUGH_SWAG);
        if (error) {
            printf("Yo, the recipe is too lit! Error code: %d\n", error);
            return error;
        }
    }

    // Finally, let's close the file and hope for the best!
    if (fclose(file) != 0) {
        int error = handle_error(ERR_TOO_LIT);
        if (error) {
            printf("Whoa, we partied too hard closing the file! Error code: %d\n", error);
            return error;
        }
    }

    // If we made it through all that madness, we're the ultimate error-handling champs!
    printf("Yo, we conquered error handling! Check out this delicious recipe:\n%s\n", recipe);
    return 0;
}