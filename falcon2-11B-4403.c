//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));

    int question1 = rand() % 100;
    int question2 = rand() % 100;
    int question3 = rand() % 100;

    printf("Ask me a question and I will tell you your future:\n");
    printf("Question 1: %d\n", question1);
    printf("Question 2: %d\n", question2);
    printf("Question 3: %d\n\n", question3);

    int answer1 = rand() % 10;
    int answer2 = rand() % 10;
    int answer3 = rand() % 10;

    printf("Answer 1: %d\n", answer1);
    printf("Answer 2: %d\n", answer2);
    printf("Answer 3: %d\n\n", answer3);

    if (answer1 == question1) {
        printf("Your future is bright and successful!\n");
    } else if (answer1 > question1) {
        printf("Your future is challenging, but you will overcome obstacles and succeed!\n");
    } else if (answer1 < question1) {
        printf("Your future is uncertain, but you will find your way and achieve your goals!\n");
    }

    if (answer2 == question2) {
        printf("Your future is full of adventure and excitement!\n");
    } else if (answer2 > question2) {
        printf("Your future is adventurous, but you will need to be cautious and wise!\n");
    } else if (answer2 < question2) {
        printf("Your future is full of surprises and surprises!\n");
    }

    if (answer3 == question3) {
        printf("Your future is peaceful and harmonious!\n");
    } else if (answer3 > question3) {
        printf("Your future is peaceful, but you will need to be mindful and compassionate!\n");
    } else if (answer3 < question3) {
        printf("Your future is full of love and happiness!\n");
    }

    return 0;
}