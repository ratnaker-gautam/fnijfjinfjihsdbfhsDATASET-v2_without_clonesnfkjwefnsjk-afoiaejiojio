//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

void display_instructions() {
    printf("**** Typing Speed Test: A Tragedy in Typing ****\n");
    printf("To practice, thou must type the lines below:\n");
    printf("\"But, soft! What light through yonder window breaks?\"\n");
    printf("Ready thy fingers, and strike the keys!\n");
    printf("When thou art ready, press Enter to begin...\n");
    getchar();
}

void start_typing_test(const char *text) {
    char input[256];
    time_t start_time, end_time;

    printf("\nType the following line:\n");
    printf("\"%s\"\n", text);
    printf("Begin in three...\n");
    sleep(1);
    printf("Two...\n");
    sleep(1);
    printf("One...\n");
    sleep(1);
    printf("Go!\n");

    start_time = time(NULL);
    
    fgets(input, sizeof(input), stdin);
    
    end_time = time(NULL);

    // Calculate time taken and accuracy
    double time_taken = difftime(end_time, start_time);
    int correct_chars = 0;

    // Check for correct typing
    for (int i = 0; i < strlen(text); i++) {
        if (input[i] == text[i]) {
            correct_chars++;
        }
    }
    
    // Display results
    printf("\nThou hast typed:\n\"%s\"\n", input);
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Accuracy: %.2f%%\n", ((double)correct_chars / strlen(text)) * 100);
}

int main() {
    const char *quote = "But, soft! What light through yonder window breaks?";
    
    display_instructions();
    start_typing_test(quote);
    
    printf("\nThe end of thy test, fair user. Thy typing doth dance!\n");
    printf("Wouldst thou care to play again? (y/n): ");

    char choice;
    scanf(" %c", &choice);
    while (choice == 'y' || choice == 'Y') {
        display_instructions();
        start_typing_test(quote);
        printf("\nWouldst thou care to play again? (y/n): ");
        scanf(" %c", &choice);
    }

    printf("Farewell, sweet user! May thy typing speed ever improve!\n");
    return 0;
}