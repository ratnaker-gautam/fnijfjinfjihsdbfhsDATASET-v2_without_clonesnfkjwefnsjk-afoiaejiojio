//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: shocked
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_QUESTION 10
#define MAX_OPTION 4
#define MAX_ANSWER 100

struct Question{
    char question[MAX_QUESTION];
    char option[MAX_OPTION][MAX_ANSWER];
    int correct_answer;
};

int main(){
    int num_question,i,j,user_score=0;
    printf("Enter the number of questions:\n");
    scanf("%d",&num_question);

    struct Question questions[num_question];

    for(i=0;i<num_question;i++){
        printf("Enter question %d:\n",i+1);
        scanf("%s",questions[i].question);
        printf("Enter the number of options:\n");
        scanf("%d",&questions[i].correct_answer);
        for(j=0;j<questions[i].correct_answer;j++){
            printf("Enter option %d:\n",j+1);
            scanf("%s",questions[i].option[j]);
        }
    }

    printf("Online Examination System\n");
    printf("------------------------------------\n");
    for(i=0;i<num_question;i++){
        printf("Question %d: %s\n",i+1,questions[i].question);
        for(j=0;j<questions[i].correct_answer;j++){
            printf("Option %d: %s\n",j+1,questions[i].option[j]);
        }
        printf("Your answer: ");
        scanf("%s",&questions[i].option[0]);
        if(strcmp(questions[i].option[0],questions[i].option[questions[i].correct_answer-1])==0){
            printf("Correct answer!\n");
            user_score++;
        }
        else{
            printf("Wrong answer!\n");
        }
    }

    printf("------------------------------------\n");
    printf("Your score: %d/%d\n",user_score,num_question);

    return 0;
}