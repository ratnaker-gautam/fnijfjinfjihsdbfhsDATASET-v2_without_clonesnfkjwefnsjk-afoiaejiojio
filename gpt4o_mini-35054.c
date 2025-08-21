//GPT-4o-mini DATASET v1.0 Category: Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PHRASES 10
#define MAX_LENGTH 256

void print_welcome_message() {
    printf("****************************************\n");
    printf("*         Welcome to Love Letter       *\n");
    printf("****************************************\n");
    printf("Compose a heartfelt love letter with something special.\n\n");
}

void display_phrases(char phrases[MAX_PHRASES][MAX_LENGTH], int count) {
    printf("Choose from the following romantic phrases:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, phrases[i]);
    }
}

void combine_phrases(char *letter, char phrases[MAX_PHRASES][MAX_LENGTH], int *chosen_indices, int count) {
    for (int i = 0; i < count; i++) {
        strcat(letter, phrases[chosen_indices[i]]);
        strcat(letter, "\n");
    }
}

int main() {
    char phrases[MAX_PHRASES][MAX_LENGTH] = {
        "My dearest, you are the light that brightens my darkest days.",
        "With you, I have discovered a love I never knew existed.",
        "Your smile is like a sunrise, warming my heart each day.",
        "In your eyes, I see my universe and all my dreams.",
        "Every moment spent with you is a moment I treasure forever.",
        "You are the missing piece that makes my heart whole.",
        "I love you more than words can express, infinitely and beyond.",
        "Your laughter is my favorite melody, playing in my heart.",
        "Together, we can conquer the world; our love is unstoppable.",
        "In a sea of people, my eyes only search for you."
    };

    int num_phrases = MAX_PHRASES;
    int letter_length = MAX_LENGTH * num_phrases + 256; // Extra space for formatting
    char letter[letter_length];
    memset(letter, 0, sizeof(letter)); // Clear the letter buffer

    int num_choices = 0; // Number of phrases the user wants in the letter
    int chosen_indices[MAX_PHRASES] = {0};

    print_welcome_message();

    printf("How many phrases would you like to include in your love letter (1 to %d)? ", num_phrases);
    scanf("%d", &num_choices);
    if (num_choices < 1 || num_choices > num_phrases) {
        printf("Invalid number of phrases. Exiting.\n");
        return 1;
    }

    display_phrases(phrases, num_phrases);
    
    printf("Select your phrases by entering their numbers (space-separated):\n");

    for (int i = 0; i < num_choices; i++) {
        scanf("%d", &chosen_indices[i]);
        if (chosen_indices[i] < 1 || chosen_indices[i] > num_phrases) {
            printf("Invalid choice. Exiting.\n");
            return 1;
        }
        chosen_indices[i]--; // Adjust for zero-based index
    }

    printf("\nYour Love Letter:\n");
    strcat(letter, "My Beloved,\n\n");
    combine_phrases(letter, phrases, chosen_indices, num_choices);
    strcat(letter, "Forever Yours,\n\nA Love-Struck Poet\n");

    printf("%s", letter);
    printf("****************************************\n");
    printf("Thank you for using Love Letter Generator!\n");
    
    return 0;
}