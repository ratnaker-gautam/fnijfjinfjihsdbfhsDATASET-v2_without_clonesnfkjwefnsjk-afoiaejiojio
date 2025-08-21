//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 26

struct question {
    char question[MAX_QUESTIONS];
    char options[MAX_OPTIONS][MAX_ANSWERS];
    char answer[MAX_ANSWERS];
};

void main() {
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    char ch;
    struct question qs[10];
  
    printf("Welcome to the Online Examination System!\n");
    printf("Please enter the number of questions: ");
    scanf("%d", &n);
  
    for(i=0; i<n; i++) {
        printf("\nEnter question %d:\n", i+1);
        fgets(qs[i].question, MAX_QUESTIONS, stdin);
        printf("Enter the number of options: ");
        scanf("%d", &m);
        for(j=0; j<m; j++) {
            printf("Enter option %d:\n", j+1);
            fgets(qs[i].options[j], MAX_ANSWERS, stdin);
        }
        printf("Enter the correct answer (A/B/C/D): ");
        scanf(" %c", &ch);
        qs[i].answer[0] = ch;
    }
  
    printf("\n\nExamination Starts...\n");
    for(i=0; i<n; i++) {
        printf("\nQuestion %d:\n%s", i+1, qs[i].question);
        for(j=0; j<qs[i].answer[0]-'A'+1; j++) {
            printf("\n%c. %s", (char)(j+'A'), qs[i].options[j]);
        }
        printf("\nEnter your answer (A/B/C/D): ");
        scanf(" %c", &ch);
        if(ch == qs[i].answer[0]) {
            printf("\nCorrect Answer!");
        } else {
            printf("\nWrong Answer!");
        }
    }
  
    printf("\n\nExamination Ends...\n");
    return 0;
}