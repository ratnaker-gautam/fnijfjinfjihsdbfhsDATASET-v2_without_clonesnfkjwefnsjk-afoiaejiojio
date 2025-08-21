//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Cyberpunk Password Strength Checker
#define MAX_PASSWORD_LENGTH 128
#define MIN_PASSWORD_LENGTH 8
#define SCORE_LENGTH 3

typedef struct {
    int length_score;
    int upper_case_score;
    int lower_case_score;
    int digit_score;
    int special_char_score;
} StrengthScores;

// Function prototypes
StrengthScores calculate_strength_scores(const char* password);
void display_strength_score(int total_score);
void print_strength_analysis(const char* password, StrengthScores scores);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Cyberpunk Password Strength Checker.\n");
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    // Check for password validity
    if(strlen(password) < MIN_PASSWORD_LENGTH) {
        printf("Your password is too short! Minimum length is %d characters.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    // Calculate strength scores
    StrengthScores scores = calculate_strength_scores(password);
    int total_score = scores.length_score + scores.upper_case_score +
                      scores.lower_case_score + scores.digit_score +
                      scores.special_char_score;

    // Display the total score
    display_strength_score(total_score);

    // Print strength analysis
    print_strength_analysis(password, scores);

    return 0;
}

// Function to calculate the strength scores
StrengthScores calculate_strength_scores(const char* password) {
    StrengthScores scores = {0};
    int length = strlen(password);

    // Calculate length score
    scores.length_score = (length >= 16) ? 5 : (length >= 12) ? 4 : (length >= 8) ? 3 : 0;

    // Score components
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for(int i = 0; i < length; i++) {
        if(isupper(password[i])) has_upper = 1;
        else if(islower(password[i])) has_lower = 1;
        else if(isdigit(password[i])) has_digit = 1;
        else has_special = 1;
    }

    // Calculate individual scores
    scores.upper_case_score = has_upper ? 2 : 0;
    scores.lower_case_score = has_lower ? 2 : 0;
    scores.digit_score = has_digit ? 2 : 0;
    scores.special_char_score = has_special ? 3 : 0;

    return scores;
}

// Function to display total strength score
void display_strength_score(int total_score) {
    printf("Total Strength Score: %d\n", total_score);
}

// Function to provide a detailed strength analysis
void print_strength_analysis(const char* password, StrengthScores scores) {
    printf("Detailed Strength Analysis:\n");
    printf(" - Length Score: %d\n", scores.length_score);
    printf(" - Uppercase Letters: %s\n", scores.upper_case_score ? "Present" : "Absent");
    printf(" - Lowercase Letters: %s\n", scores.lower_case_score ? "Present" : "Absent");
    printf(" - Digits: %s\n", scores.digit_score ? "Present" : "Absent");
    printf(" - Special Characters: %s\n", scores.special_char_score ? "Present" : "Absent");

    // Interpret total score
    if (scores.length_score == 0) {
        printf("Your password is too weak. Consider adding more characters.\n");
    } else if (scores.length_score < 4) {
        printf("Your password is weak. Try including a mix of characters.\n");
    } else if (scores.length_score >= 4 && scores.upper_case_score + scores.lower_case_score +
               scores.digit_score + scores.special_char_score > 5) {
        printf("Your password is strong! You're ready to survive in the neon-lit streets!\n");
    } else {
        printf("Your password is moderate. Safe for now, but be vigilant.\n");
    }
}