//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Cyberpunk
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void main()
{
    int choice, correct_ans = 0, total_ques;
    char name[20], ans[4][20];
    struct
    {
        char element[20];
        char symbol[5];
        int atomic_number, group, period;
        char category[20];
    } periodic_table[118];

    FILE *fp;
    fp = fopen("periodic_table.txt", "r");

    if(fp == NULL)
    {
        printf("Error opening file\n");
        exit(0);
    }

    fscanf(fp, "%s %s %d %d %s", periodic_table[0].element, periodic_table[0].symbol, &periodic_table[0].atomic_number, &periodic_table[0].group, periodic_table[0].category);
    total_ques = 0;

    while(!feof(fp))
    {
        fscanf(fp, "%s %s %d %d %s", periodic_table[total_ques].element, periodic_table[total_ques].symbol, &periodic_table[total_ques].atomic_number, &periodic_table[total_ques].group, periodic_table[total_ques].category);
        total_ques++;
    }

    fclose(fp);

    printf("\n\nWelcome to the Cyberpunk Periodic Table Quiz!\n\n");

    srand(time(NULL));
    int rand_index;

    for(int i = 0; i < 10; i++)
    {
        rand_index = rand() % 118;
        strcpy(ans[i], periodic_table[rand_index].element);
        strcpy(name, periodic_table[rand_index].symbol);
    }

    for(int i = 0; i < 10; i++)
    {
        printf("\nQuestion %d: What is the name of the element with symbol %s?\n", i+1, name);
        scanf("%s", ans[i]);

        if(strcmp(ans[i], periodic_table[i].element) == 0)
        {
            printf("\nCorrect!\n");
            correct_ans++;
        }
        else
        {
            printf("\nIncorrect. The correct answer is %s.\n", periodic_table[i].element);
        }
    }

    printf("\n\nYour final score is %d out of 10.\n", correct_ans);

    return 0;
}