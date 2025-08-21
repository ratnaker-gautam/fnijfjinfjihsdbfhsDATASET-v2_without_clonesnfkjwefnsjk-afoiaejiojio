//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_USERS 5
#define MAX_USERNAME_LENGTH 20

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    double result;
} User;

void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Sin\n");
    printf("6. Cos\n");
    printf("7. Tan\n");
    printf("8. Exit\n");
    printf("Select an operation: ");
}

void add(double a, double b, User *user) {
    user->result = a + b;
}

void subtract(double a, double b, User *user) {
    user->result = a - b;
}

void multiply(double a, double b, User *user) {
    user->result = a * b;
}

void divide(double a, double b, User *user) {
    if(b != 0) {
        user->result = a / b;
    } else {
        printf("Error: Division by zero.\n");
        user->result = NAN;
    }
}

void sine(double a, User *user) {
    user->result = sin(a);
}

void cosine(double a, User *user) {
    user->result = cos(a);
}

void tangent(double a, User *user) {
    user->result = tan(a);
}

int main() {
    User users[MAX_USERS];
    int userCount = 0;

    // Initialize users
    for(int i = 0; i < MAX_USERS; i++) {
        sprintf(users[i].username, "User%d", i + 1);
        users[i].result = 0;
    }

    while(1) {
        int choice;
        double num1, num2;
        printf("\nEnter your username (User1 to User5): ");
        char username[MAX_USERNAME_LENGTH];
        scanf("%s", username);

        int userIndex = -1;
        for(int i = 0; i < MAX_USERS; i++) {
            if(strcmp(users[i].username, username) == 0) {
                userIndex = i;
                break;
            }
        }

        if(userIndex == -1) {
            printf("Invalid username. Please try again.\n");
            continue;
        }

        displayMenu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                add(num1, num2, &users[userIndex]);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                subtract(num1, num2, &users[userIndex]);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                multiply(num1, num2, &users[userIndex]);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                divide(num1, num2, &users[userIndex]);
                break;
            case 5:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                sine(num1, &users[userIndex]);
                break;
            case 6:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                cosine(num1, &users[userIndex]);
                break;
            case 7:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                tangent(num1, &users[userIndex]);
                break;
            case 8:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                continue;
        }

        printf("%s, your result is: %.2f\n", users[userIndex].username, users[userIndex].result);
    }

    return 0;
}