//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Create a virtual exam hall
    int hall_size = 100;
    char **hall = (char **)malloc(hall_size * sizeof(char *));
    for (int i = 0; i < hall_size; i++)
    {
        hall[i] = (char *)malloc(1024 * sizeof(char));
    }

    // Register students
    int num_students = 5;
    struct student
    {
        char name[20];
        int roll_no;
        int marks[5];
    } students[num_students];

    // Assign seats
    for (int i = 0; i < num_students; i++)
    {
        students[i].roll_no = i + 1;
        students[i].marks[0] = rand() % 101;
        students[i].marks[1] = rand() % 101;
        students[i].marks[2] = rand() % 101;
        students[i].marks[3] = rand() % 101;
        students[i].marks[4] = rand() % 101;
    }

    // Start the exam
    int exam_time = 60;
    int time_elapsed = 0;
    while (time_elapsed < exam_time)
    {
        // Tick-tock
        time_elapsed++;

        // Play a funny sound
        system("play sound.mp3");

        // Randomly shuffle students' minds
        for (int i = 0; i < num_students; i++)
        {
            int mark_swap = rand() % 5;
            int temp_mark = students[i].marks[mark_swap];
            students[i].marks[mark_swap] = students[i].marks[0];
            students[i].marks[0] = temp_mark;
        }

        // Print the exam progress
        for (int i = 0; i < num_students; i++)
        {
            printf("Student %d: Marks: ", students[i].roll_no);
            for (int j = 0; j < 5; j++)
            {
                printf("%d ", students[i].marks[j]);
            }
            printf("\n");
        }
    }

    // End the exam
    printf("The exam is over! Congratulations to the winner!");

    // Free memory
    for (int i = 0; i < hall_size; i++)
    {
        free(hall[i]);
    }
    free(hall);

    return 0;
}