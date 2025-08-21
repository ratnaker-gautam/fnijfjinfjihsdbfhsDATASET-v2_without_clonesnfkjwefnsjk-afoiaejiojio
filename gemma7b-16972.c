//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // The Great Hall of Learning
    int hall_of_learning = 1;
    int student_id = 1;
    char student_name[20];
    int score = 0;

    printf("Welcome to the Grand Hall of Learning, young scholar!\n");
    printf("Please tell me your name: ");
    scanf("%s", student_name);

    // A Spellbinding Journey Through the Tests
    while (hall_of_learning)
    {
        // The Enchanted Scroll of Knowledge
        int test_num = 1;
        int question_num = 1;
        char question[200];
        char answer[20];

        printf("Enter the test number: ");
        scanf("%d", &test_num);

        printf("Enter the question number: ");
        scanf("%d", &question_num);

        printf("Please answer the question: ");
        scanf("%s", answer);

        // The Oracle's Wisdom
        if (answer == question)
        {
            score++;
            printf("Your answer is correct. You have earned a point!\n");
        }
        else
        {
            printf("Your answer is incorrect. The truth lies elsewhere.\n");
        }

        // The Final Battle Against the Evil Overlord
        if (score >= 5)
        {
            hall_of_learning = 0;
            printf("Congratulations, %s! You have conquered the evil overlord and won the prize!\n", student_name);
        }
    }

    return 0;
}