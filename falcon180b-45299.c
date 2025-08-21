//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));

    int num_problems = rand() % 6 + 1;

    for (int i = 0; i < num_problems; i++) {
        int problem_type = rand() % 4;

        switch (problem_type) {
            case 0:
                // Addition problem
                int num1 = rand() % 100 + 1;
                int num2 = rand() % 100 + 1;
                int answer = num1 + num2;

                printf("Solve the following addition problem:\n");
                printf("%d + %d = ", num1, num2);

                int user_answer;
                scanf("%d", &user_answer);

                if (user_answer == answer) {
                    printf("Correct!\n");
                } else {
                    printf("Incorrect. The correct answer is %d.\n", answer);
                }

                break;

            case 1:
                // Subtraction problem
                num1 = rand() % 100 + 1;
                num2 = rand() % 100 + 1;
                answer = num1 - num2;

                printf("Solve the following subtraction problem:\n");
                printf("%d - %d = ", num1, num2);

                scanf("%d", &user_answer);

                if (user_answer == answer) {
                    printf("Correct!\n");
                } else {
                    printf("Incorrect. The correct answer is %d.\n", answer);
                }

                break;

            case 2:
                // Multiplication problem
                num1 = rand() % 100 + 1;
                num2 = rand() % 100 + 1;
                answer = num1 * num2;

                printf("Solve the following multiplication problem:\n");
                printf("%d * %d = ", num1, num2);

                scanf("%d", &user_answer);

                if (user_answer == answer) {
                    printf("Correct!\n");
                } else {
                    printf("Incorrect. The correct answer is %d.\n", answer);
                }

                break;

            case 3:
                // Division problem
                num1 = rand() % 100 + 1;
                num2 = rand() % 100 + 1;
                answer = num1 / num2;

                printf("Solve the following division problem:\n");
                printf("%d / %d = ", num1, num2);

                scanf("%d", &user_answer);

                if (user_answer == answer) {
                    printf("Correct!\n");
                } else {
                    printf("Incorrect. The correct answer is %d.\n", answer);
                }

                break;
        }
    }

    return 0;
}