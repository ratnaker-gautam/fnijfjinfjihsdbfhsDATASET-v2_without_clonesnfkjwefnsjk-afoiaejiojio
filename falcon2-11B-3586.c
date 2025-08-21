//Falcon2-11B DATASET v1.0 Category: Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0)); // Seed the random number generator with the current time

    char clue1[100];
    char clue2[100];
    char clue3[100];

    strcpy(clue1, "A gentleman's house on Baker Street");
    strcpy(clue2, "The key is hidden in a pipe");
    strcpy(clue3, "The pipe is in a closet");

    printf("You are Sherlock Holmes, the greatest detective of all time. A mystery has befallen London and you must solve it!\n\n");

    printf("You receive a letter from a client who needs your help.\n");
    printf("The letter says:\n");
    printf("    'Dear Mr. Holmes,\n");
    printf("    'I have a mystery that has befallen my house on Baker Street. My key is missing and I suspect that someone has stolen it.\n");
    printf("    'I have searched everywhere and cannot find it. I fear that my house is no longer safe.\n");
    printf("    'Please, Mr. Holmes, I implore you to solve this mystery and help me protect my home.\n");
    printf("    'Thank you,\n");
    printf("    'Your client,\n");
    printf("    '[Your Name]\n");

    printf("What is your response to the client's letter?\n");
    printf("A. I will investigate the matter immediately.\n");
    printf("B. I am too busy to take on new cases.\n");
    printf("C. I will need more information before I can proceed.\n");

    char response[100];
    scanf("%s", response);

    if (strcmp(response, "A") == 0) {
        printf("You decide to investigate the matter immediately.\n");
        printf("You arrive at the client's house on Baker Street and begin your investigation.\n");

        printf("You search the house for the missing key and find the following clues:\n");
        printf("%s\n", clue1);
        printf("%s\n", clue2);
        printf("%s\n", clue3);

        printf("What do you think is the solution to the mystery?\n");
        printf("A. The key is hidden in a pipe.\n");
        printf("B. The key is hidden in a closet.\n");
        printf("C. The key is hidden in a drawer.\n");

        char solution[100];
        scanf("%s", solution);

        if (strcmp(solution, "A") == 0) {
            printf("You deduce that the key is hidden in a pipe.\n");
            printf("You search the house for a pipe and find one in the closet.\n");
            printf("You open the pipe and find the missing key!\n");
            printf("Congratulations, Mr. Holmes! You have solved the mystery!\n");
        } else if (strcmp(solution, "B") == 0) {
            printf("You deduce that the key is hidden in a closet.\n");
            printf("You search the house for a closet and find one in the hallway.\n");
            printf("You open the closet and find the missing key!\n");
            printf("Congratulations, Mr. Holmes! You have solved the mystery!\n");
        } else if (strcmp(solution, "C") == 0) {
            printf("You deduce that the key is hidden in a drawer.\n");
            printf("You search the house for a drawer and find one in the living room.\n");
            printf("You open the drawer and find the missing key!\n");
            printf("Congratulations, Mr. Holmes! You have solved the mystery!\n");
        } else {
            printf("You were incorrect in your deduction.\n");
            printf("The mystery remains unsolved.\n");
        }
    } else if (strcmp(response, "B") == 0) {
        printf("You decide to decline the client's request.\n");
    } else if (strcmp(response, "C") == 0) {
        printf("You decide to request more information from the client.\n");
        printf("What information do you request from the client?\n");
        printf("A. The client's name.\n");
        printf("B. The date and time of the incident.\n");
        printf("C. The client's occupation.\n");

        char information[100];
        scanf("%s", information);

        if (strcmp(information, "A") == 0) {
            printf("You request the client's name.\n");
            printf("What is the client's name?\n");
            printf("A. John Smith\n");
            printf("B. Jane Doe\n");
            printf("C. Michael Brown\n");

            char name[100];
            scanf("%s", name);

            if (strcmp(name, "A") == 0) {
                printf("The client's name is John Smith.\n");
            } else if (strcmp(name, "B") == 0) {
                printf("The client's name is Jane Doe.\n");
            } else if (strcmp(name, "C") == 0) {
                printf("The client's name is Michael Brown.\n");
            } else {
                printf("You were unable to obtain the client's name.\n");
            }
        } else if (strcmp(information, "B") == 0) {
            printf("You request the date and time of the incident.\n");
            printf("What is the date and time of the incident?\n");
            printf("A. January 1, 2022 at 12:00 PM\n");
            printf("B. December 31, 2021 at 11:59 PM\n");
            printf("C. February 2, 2022 at 1:00 AM\n");

            char date_time[100];
            scanf("%s", date_time);

            if (strcmp(date_time, "A") == 0) {
                printf("The incident occurred on January 1, 2022 at 12:00 PM.\n");
            } else if (strcmp(date_time, "B") == 0) {
                printf("The incident occurred on December 31, 2021 at 11:59 PM.\n");
            } else if (strcmp(date_time, "C") == 0) {
                printf("The incident occurred on February 2, 2022 at 1:00 AM.\n");
            } else {
                printf("You were unable to obtain the date and time of the incident.\n");
            }
        } else if (strcmp(information, "C") == 0) {
            printf("You request the client's occupation.\n");
            printf("What is the client's occupation?\n");
            printf("A. Lawyer\n");
            printf("B. Doctor\n");
            printf("C. Engineer\n");

            char occupation[100];
            scanf("%s", occupation);

            if (strcmp(occupation, "A") == 0) {
                printf("The client is a lawyer.\n");
            } else if (strcmp(occupation, "B") == 0) {
                printf("The client is a doctor.\n");
            } else if (strcmp(occupation, "C") == 0) {
                printf("The client is an engineer.\n");
            } else {
                printf("You were unable to obtain the client's occupation.\n");
            }
        } else {
            printf("You request a piece of information that is not available.\n");
        }
    } else {
        printf("You do not respond to the client's letter.\n");
    }

    return 0;
}