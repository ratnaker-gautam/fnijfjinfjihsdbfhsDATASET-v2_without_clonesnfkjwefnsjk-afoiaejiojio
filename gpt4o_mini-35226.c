//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_LEN 256

void printLoveLetter(char *loverA, char *loverB) {
    printf("O, sweet %s! Whose name doth resound in my heart,\n"
           "Thou art the sun, the moon, my guiding star.\n"
           "Without thee, I am but a wretched soul, lost in the dark,\n"
           "Yet with thine love, the world is bright, and boundless.\n\n", loverB);

    printf("To thee, my dear %s, I vow my heart,\n"
           "For in your eyes, I see my endless dreams.\n"
           "Let fate entwine our souls, a tapestry of love,\n"
           "Together, we shall conquer all, even the stars above.\n\n", loverA);
}

void heartfeltMessage(char *loverA, char *loverB) {
    char message[MAX_LEN];
    printf("Enter your heartfelt message to %s: ", loverB);
    fgets(message, MAX_LEN, stdin);
    
    // Remove newline character from fgets
    size_t len = strlen(message);
    if (len > 0 && message[len - 1] == '\n') {
        message[len - 1] = '\0';
    }

    // Construct the message
    char fullMessage[MAX_LEN * 2];
    snprintf(fullMessage, sizeof(fullMessage), "%s,\nFrom %s, with boundless love.\n", message, loverA);

    printf("\nA letter to %s:\n%s\n", loverB, fullMessage);
}

void createDramaticDialogue(char *loverA, char *loverB) {
    char dialogue[3][MAX_LEN] = {
        "But, O my love! Our families doth keep us apart.",
        "Fear not, for love knows no boundaries, not even the Capulet or Montague!",
        "We shall write our own destiny, bound by passion and tears."
    };

    printf("\nA dialogue of the lovers:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s\n", dialogue[i]);
    }
}

int main() {
    char romeo[MAX_LEN], juliet[MAX_LEN];
    
    printf("Enter the name of the first lover (e.g., Romeo): ");
    fgets(romeo, MAX_LEN, stdin);
    printf("Enter the name of the second lover (e.g., Juliet): ");
    fgets(juliet, MAX_LEN, stdin);
    
    // Remove newline character from fgets
    size_t lenRomeo = strlen(romeo);
    if (lenRomeo > 0 && romeo[lenRomeo - 1] == '\n') {
        romeo[lenRomeo - 1] = '\0';
    }
    
    size_t lenJuliet = strlen(juliet);
    if (lenJuliet > 0 && juliet[lenJuliet - 1] == '\n') {
        juliet[lenJuliet - 1] = '\0';
    }

    // Print Love Letter
    printLoveLetter(romeo, juliet);

    // Heartfelt message
    heartfeltMessage(romeo, juliet);

    // Dramatic Dialogue
    createDramaticDialogue(romeo, juliet);

    return 0;
}