//Code Llama-13B DATASET v1.0 Category: Math exercise ; Style: scalable
// A scalable C Math exercise program
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_EXERCISES 100
#define MAX_QUESTIONS 10

typedef struct {
    int type; // 1: addition, 2: subtraction, 3: multiplication, 4: division
    int num1;
    int num2;
    int answer;
} exercise;

int main() {
    // Initialize the exercise array
    exercise exercises[MAX_EXERCISES];
    for (int i = 0; i < MAX_EXERCISES; i++) {
        exercises[i].type = rand() % 4 + 1;
        exercises[i].num1 = rand() % 10 + 1;
        exercises[i].num2 = rand() % 10 + 1;
        exercises[i].answer = 0;
    }

    // Generate the exercises
    for (int i = 0; i < MAX_EXERCISES; i++) {
        switch (exercises[i].type) {
            case 1:
                exercises[i].answer = exercises[i].num1 + exercises[i].num2;
                break;
            case 2:
                exercises[i].answer = exercises[i].num1 - exercises[i].num2;
                break;
            case 3:
                exercises[i].answer = exercises[i].num1 * exercises[i].num2;
                break;
            case 4:
                exercises[i].answer = exercises[i].num1 / exercises[i].num2;
                break;
        }
    }

    // Print the exercises
    for (int i = 0; i < MAX_EXERCISES; i++) {
        printf("Exercise %d: %d %s %d = ", i + 1, exercises[i].num1,
                (exercises[i].type == 1) ? "+" : ((exercises[i].type == 2) ? "-" :
                    ((exercises[i].type == 3) ? "*" : "/")), exercises[i].num2);
        int answer = 0;
        scanf("%d", &answer);
        if (answer == exercises[i].answer) {
            printf("Correct!\n");
        } else {
            printf("Incorrect, the correct answer is %d.\n", exercises[i].answer);
        }
    }

    return 0;
}