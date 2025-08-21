//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: mathematical
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define Max 100

struct Question {
    char Q[Max];
    char A[Max];
    char B[Max];
    char C[Max];
    char D[Max];
    char Ans[Max];
};

struct Exam {
    int NoQ;
    struct Question Q[Max];
};

void main() {
    int i, j, k, l, count = 0, score = 0;
    char ch;
    struct Exam exam;

    printf("\nEnter the number of questions: ");
    scanf("%d", &exam.NoQ);

    for(i=0; i<exam.NoQ; i++) {
        printf("\nEnter question %d: ", i+1);
        scanf("%s", exam.Q[i].Q);

        printf("\nEnter option A: ");
        scanf("%s", exam.Q[i].A);

        printf("\nEnter option B: ");
        scanf("%s", exam.Q[i].B);

        printf("\nEnter option C: ");
        scanf("%s", exam.Q[i].C);

        printf("\nEnter option D: ");
        scanf("%s", exam.Q[i].D);

        printf("\nEnter the correct answer (A/B/C/D): ");
        scanf("%s", exam.Q[i].Ans);
    }

    printf("\n\nStart of Examination\n");

    for(i=0; i<exam.NoQ; i++) {
        printf("\nQuestion %d: %s\n", i+1, exam.Q[i].Q);
        printf("\nA. %s\n", exam.Q[i].A);
        printf("\nB. %s\n", exam.Q[i].B);
        printf("\nC. %s\n", exam.Q[i].C);
        printf("\nD. %s\n", exam.Q[i].D);

        printf("\nEnter your solution (A/B/C/D): ");
        scanf("%s", ch);

        if(tolower(ch) == tolower(exam.Q[i].Ans)) {
            score++;
            printf("\nCorrect Answer\n");
        } else {
            printf("\nIncorrect Answer\n");
        }

        count++;
    }

    printf("\n\nEnd of Examination\n");
    printf("\nTotal Questions: %d", exam.NoQ);
    printf("\nCorrect Answers: %d", score);
    printf("\nPercentage Score: %.2f%%", (float)score*100/exam.NoQ);

    return 0;
}