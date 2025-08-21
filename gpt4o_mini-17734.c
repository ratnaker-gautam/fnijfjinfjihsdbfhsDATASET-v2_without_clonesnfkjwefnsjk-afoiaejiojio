//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Declare the magic number
#define MAGIC_NUMBER 42

// Function prototypes
void greet();
void show_menu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, int exp);
void silly_comment();

int main() {
    double num1, num2;
    int choice;

    greet();

    while (1) {
        show_menu();
        printf("Choose your adventure (1-6) or 0 to leave the magic realm: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("You chose to leave the realm. May the math force be with you!\n");
            break;
        }

        if (choice < 1 || choice > 6) {
            printf("Oops! That's not a valid choice. Please choose wisely or get eaten by a calculator monster!\n");
            continue;
        }

        if (choice == 5) {
            printf("Even calculators need a break! Please enter the base for your exponential adventures: ");
            scanf("%lf", &num1);
            printf("Enter the power you'd like to wield (an integer): ");
            scanf("%lf", &num2);
            printf("The result of the majestic calculation is: %.2f\n", power(num1, (int)num2));
        } else {
            printf("Enter your first number (not counting the magic number, of course!): ");
            scanf("%lf", &num1);
            printf("Enter your second number (again, not the magic number!): ");
            scanf("%lf", &num2);
            
            switch (choice) {
                case 1:
                    printf("The addition sorcery yields: %.2f\n", add(num1, num2));
                    break;
                case 2:
                    printf("The subtraction spell conjures: %.2f\n", subtract(num1, num2));
                    break;
                case 3:
                    printf("The multiplication magic creates: %.2f\n", multiply(num1, num2));
                    break;
                case 4:
                    if (num2 == 0) {
                        printf("Whoa there! Division by zero? That's against the laws of nature!\n");
                    } else {
                        printf("The division incantation results in: %.2f\n", divide(num1, num2));
                    }
                    break;
                default:
                    silly_comment();
                    break;
            }
        }
        
        silly_comment();
    }

    return 0;
}

void greet() {
    printf("Welcome to the Fantastic Furry Fiasco Calculator!\n");
    printf("Prepare for a wild ride through the land of numbers...\n");
    printf("Remember, the magic number to keep in mind is: %d\n", MAGIC_NUMBER);
}

void show_menu() {
    printf("\n--- Choose Your Mathematical Adventure ---\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power (Exponential Beasts)\n");
    printf("6. A silly comment\n");
    printf("------------------------------------------\n");
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

double power(double base, int exp) {
    return pow(base, exp);
}

void silly_comment() {
    const char *comments[] = {
        "Why did the equal sign break up with the math symbol? Because it thought he was too mean!",
        "Parallel lines have so much in common; it’s a shame they’ll never meet.",
        "Why was the obtuse angle so sad? Because it was never right!",
        "I heard the mathematician got a girlfriend; he asked her to be his equal partner!",
        "Math is like love; a simple idea but it can get complicated!",
        "You know you’re a true nerd when your calculator starts to look cooler than your friends!"
    };

    int random_index = rand() % (sizeof(comments) / sizeof(comments[0]));
    printf("%s\n", comments[random_index]);
}