//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Let's define some cheerful colors for our tracker!
#define COLOR_MAGENTA "\033[0;35m"
#define COLOR_CYAN "\033[0;36m"
#define COLOR_GREEN "\033[0;32m"
#define COLOR_YELLOW "\033[0;33m"
#define COLOR_RESET "\033[0m"

// Now, let's create a little fitness tracker!
// We'll start with some basic information:

typedef struct {
    char name[50];
    int age;
    float height;
    float weight;
} Profile;

// And we'll also track their daily steps and calories burned:

typedef struct {
    int steps;
    int calories;
} Activity;

// We'll create some helper functions to make our code more organized:

void print_profile(Profile profile) {
    printf(COLOR_MAGENTA "Name: %s\n" COLOR_RESET, profile.name);
    printf(COLOR_CYAN "Age: %d\n" COLOR_RESET, profile.age);
    printf(COLOR_GREEN "Height: %.2f meters\n" COLOR_RESET, profile.height);
    printf(COLOR_YELLOW "Weight: %.2f kilograms\n" COLOR_RESET, profile.weight);
}

void print_activity(Activity activity) {
    printf(COLOR_MAGENTA "Steps: %d\n" COLOR_RESET, activity.steps);
    printf(COLOR_CYAN "Calories burned: %d\n" COLOR_RESET, activity.calories);
}

// Now, let's write the main function where we'll create a profile, track their activity, and print it out:

int main() {
    // Create a new profile:
    Profile profile = {"Jane Doe", 25, 1.65, 60.0};

    // Track their activity:
    Activity activity = {10000, 500};

    // Print out the profile and activity:
    printf("Welcome to your fitness tracker, %s!\n", profile.name);
    print_profile(profile);
    print_activity(activity);

    // Congratulate them on their progress!
    printf(COLOR_GREEN "Keep up the great work, %s!\n" COLOR_RESET, profile.name);

    return 0;
}