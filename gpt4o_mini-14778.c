//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_LOVE_LETTERS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    char loveLetter[100];
} Sweetheart;

void expressLove(Sweetheart *sweetheart) {
    printf("Dear %s,\n", sweetheart->name);
    printf("%s\n\n", sweetheart->loveLetter);
}

void handleError(const char *message) {
    fprintf(stderr, "An error has occurred: %s\n", message);
    // Here we could also log errors to a file for future analysis
}

int main() {
    Sweetheart loves[MAX_LOVE_LETTERS];
    int loveCount = 0;

    while (loveCount < MAX_LOVE_LETTERS) {
        printf("Enter the name of your beloved (%d/%d): ", loveCount + 1, MAX_LOVE_LETTERS);
        if (fgets(loves[loveCount].name, sizeof(loves[loveCount].name), stdin) == NULL) {
            handleError("Failed to read name. No love story could bloom.");
            continue;
        }
        
        loves[loveCount].name[strcspn(loves[loveCount].name, "\n")] = 0; // Remove newline

        printf("Now, let’s craft a tender love letter for %s:\n", loves[loveCount].name);
        if (fgets(loves[loveCount].loveLetter, sizeof(loves[loveCount].loveLetter), stdin) == NULL) {
            handleError("Failed to read love letter. The heart aches in silence.");
            continue;
        }

        loves[loveCount].loveLetter[strcspn(loves[loveCount].loveLetter, "\n")] = 0; // Remove newline

        loveCount++;
    }

    printf("\nTime to share your love:\n");
    for (int i = 0; i < loveCount; i++) {
        expressLove(&loves[i]);
    }

    printf("Love nourishes the soul, reminding us of the beauty in every heart.\n");
    
    return 0;
}