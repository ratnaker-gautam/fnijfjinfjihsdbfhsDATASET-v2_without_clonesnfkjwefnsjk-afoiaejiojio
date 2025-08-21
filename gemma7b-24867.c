//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_EXAM_QUESTIONS 10

int main()
{
    system("/bin/clear");

    // Create a random password for each student
    char password[20];
    srand(time(NULL));
    for(int i = 0; i < 20; i++)
    {
        password[i] = rand() % 26 + 'a';
    }

    // Verify student password
    char input_password[20];
    printf("Enter your student password: ");
    fgets(input_password, 20, stdin);
    input_password[strcspn(input_password, "\n")] = 0;

    if(strcmp(input_password, password) != 0)
    {
        printf("Invalid student password.\n");
        exit(1);
    }

    // Generate exam questions
    char questions[MAX_EXAM_QUESTIONS][100];
    for(int i = 0; i < MAX_EXAM_QUESTIONS; i++)
    {
        questions[i][0] = 'a' + i;
        for(int j = 1; questions[i][j] = rand() % 26 + 'a'; j++)
        {

        }
    }

    // Display exam questions
    printf("**Exam Questions:**\n");
    for(int i = 0; i < MAX_EXAM_QUESTIONS; i++)
    {
        printf("Question %c:\n", questions[i][0]);
        printf("%s\n", questions[i]);
    }

    // Get student answers
    char answers[MAX_EXAM_QUESTIONS][20];
    for(int i = 0; i < MAX_EXAM_QUESTIONS; i++)
    {
        printf("Enter your answer for question %c: ", questions[i][0]);
        fgets(answers[i], 20, stdin);
        answers[i][strcspn(answers[i], "\n")] = 0;
    }

    // Check student answers
    int score = 0;
    for(int i = 0; i < MAX_EXAM_QUESTIONS; i++)
    {
        if(strcmp(answers[i], questions[i]) == 0)
        {
            score++;
        }
    }

    // Display student score
    printf("Your score: %d/%d\n", score, MAX_EXAM_QUESTIONS);

    return 0;
}