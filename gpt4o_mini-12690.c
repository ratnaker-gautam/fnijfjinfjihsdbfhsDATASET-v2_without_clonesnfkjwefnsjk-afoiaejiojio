//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int age;
    float weight;
    float height;
} User;

typedef struct {
    float distance;
    int steps;
    int caloriesBurned;
} Activity;

void welcomeMessage() {
    printf("Welcome to the Fitness Tracker!\n");
    printf("We're grateful you've chosen to improve your health with us.\n");
    printf("Let's get started!\n\n");
}

void inputUserDetails(User *user) {
    printf("Please enter your name: ");
    scanf("%49s", user->name);
    printf("Enter your age: ");
    scanf("%d", &user->age);
    printf("Enter your weight (in kg): ");
    scanf("%f", &user->weight);
    printf("Enter your height (in cm): ");
    scanf("%f", &user->height);
    printf("Thank you, %s! Your details have been recorded.\n\n", user->name);
}

void inputActivity(Activity *activity) {
    printf("Please enter the total distance you covered today (in km): ");
    scanf("%f", &activity->distance);
    printf("Enter the total steps taken today: ");
    scanf("%d", &activity->steps);
    printf("Enter the total calories burned today: ");
    scanf("%d", &activity->caloriesBurned);
    printf("Great job on your activity today! Keep it up!\n\n");
}

void displaySummary(const User *user, const Activity *activity) {
    printf("Fitness Summary for %s:\n", user->name);
    printf("Age: %d years\n", user->age);
    printf("Weight: %.2f kg\n", user->weight);
    printf("Height: %.2f cm\n", user->height);
    printf("Distance covered: %.2f km\n", activity->distance);
    printf("Steps taken: %d steps\n", activity->steps);
    printf("Calories burned: %d kcal\n", activity->caloriesBurned);
    printf("Thank you for tracking your progress. Every step counts!\n");
    printf("Keep aiming for your fitness goals!\n");
}

float calculateBMI(const User *user) {
    float heightInMeters = user->height / 100.0;
    return user->weight / (heightInMeters * heightInMeters);
}

void displayBMI(const User *user) {
    float bmi = calculateBMI(user);
    printf("Your BMI is: %.2f\n", bmi);
    
    if (bmi < 18.5)
        printf("You're underweight. Let's work together to reach a healthy weight.\n");
    else if (bmi < 24.9)
        printf("You have a healthy weight. Keep it up!\n");
    else if (bmi < 29.9)
        printf("You're overweight. We can find ways to work on this together.\n");
    else
        printf("You're in the obese category. Don't hesitate to seek help.\n");

    printf("Remember, your health journey is important to us!\n");
}

void dailyMotivation() {
    const char *motivations[] = {
        "Every day is a new opportunity to improve yourself.",
        "Push yourself because no one else is going to do it for you.",
        "Great things never come from comfort zones.",
        "Dream it. Wish it. Do it.",
        "Success doesn’t just find you. You have to go out and get it."
    };

    int randomIndex = rand() % 5;
    printf("Motivation for today: %s\n", motivations[randomIndex]);
}

int main() {
    User user;
    Activity activity;
    
    welcomeMessage();
    inputUserDetails(&user);
    inputActivity(&activity);
    displaySummary(&user, &activity);
    displayBMI(&user);
    dailyMotivation();

    printf("\nThank you for using the Fitness Tracker! We appreciate your commitment to health.\n");
    printf("See you tomorrow!\n");
    
    return 0;
}