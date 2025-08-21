//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

// A wise function to cleanse the input, gentle like the summer breeze.
void sanitizeInput(char *input) {
    char sanitized[MAX_INPUT];
    int j = 0;

    // Traverse each character of the input.
    for (int i = 0; input[i] != '\0'; i++) {
        // Accept only alphabets and space, like a lover's embrace.
        if (isalpha(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        } else {
            // Edits the imperfection, casting away the sullen and vile.
            printf("Alas! The character '%c' is banished from our love!\n", input[i]);
        }
    }
    sanitized[j] = '\0'; // A sweet conclusion, marking the end of this tale.

    // Return the sanitized input, pure and bright.
    strcpy(input, sanitized);
}

// A fleeting love story to gather names from the audience.
void gatherNames() {
    char name1[MAX_INPUT], name2[MAX_INPUT];

    printf("Enter the name of a fairest maiden (Juliet): ");
    fgets(name1, sizeof(name1), stdin);
    name1[strcspn(name1, "\n")] = 0; // Remove the newline character, like a misstep corrected.

    printf("Enter the name of a noble gentleman (Romeo): ");
    fgets(name2, sizeof(name2), stdin);
    name2[strcspn(name2, "\n")] = 0; // Again, casting aside the ghost of unwanted input.

    // Sanitize the names, as love must never be marred by ill intentions.
    sanitizeInput(name1);
    sanitizeInput(name2);

    // A declaration of love, echoing throughout Verona.
    printf("Oh sweet Juliet, your name hath been whispered: '%s'\n", name1);
    printf("And brave Romeo, your heart speaks through the name: '%s'\n", name2);

    // Unite in a sacred vow of love free from impurities.
    if (strcmp(name1, "") == 0 || strcmp(name2, "") == 0) {
        printf("But lo! Love cannot sing without names pure and true!\n");
    } else {
        printf("Thus, let us cherish this love, clear as the starry night!\n");
    }
}

// The grand ball that ignites the story of woe and joy.
int main() {
    printf("In fair Verona, where we lay our scene,\n");
    gatherNames(); // The gathering of love's names.

    printf("As the night falls, the tale of Romeo and Juliet unfolds...\n");
    // Hereupon, a promise of adventure lies ahead. 
    // A spooling of fateful strings of destiny.

    return 0; // A finish, however bittersweet, closes the curtain.
}