//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int ID;
    char Name[50];
    int Age;
    int Votes;
} Candidate;

int main() {
    int n, i, j;
    char option;
    int choice;
    Candidate candidates[100];
    char name[50];

    //initialize candidate
    for(i = 0; i < 100; i++) {
        candidates[i].ID = 0;
        candidates[i].Name[0] = '\0';
        candidates[i].Age = 0;
        candidates[i].Votes = 0;
    }

    printf("\nElectronic Voting System\n\n");
    printf("-------------------------\n");
    printf("1. Register New Candidate\n");
    printf("2. Vote for Candidate\n");
    printf("3. View Result\n");
    printf("4. Quit\n");
    printf("-------------------------\n");
    printf("Enter your choice: ");
    scanf("%d", &option);

    switch(option) {
        case 1:
            for(i = 0; i < 100; i++) {
                if(candidates[i].ID == 0) {
                    printf("Enter Candidate ID: ");
                    scanf("%d", &candidates[i].ID);
                    printf("Enter Candidate Name: ");
                    scanf("%s", name);
                    strcpy(candidates[i].Name, name);
                    printf("Enter Candidate Age: ");
                    scanf("%d", &candidates[i].Age);
                    printf("Enter Candidate Votes: ");
                    scanf("%d", &candidates[i].Votes);
                    break;
                }
            }
            break;
        case 2:
            printf("\nVoting Menu\n");
            printf("-------------------------\n");
            printf("1. Vote for Candidate\n");
            printf("2. Exit Voting\n");
            printf("-------------------------\n");
            printf("Enter your choice: ");
            scanf("%d", &option);
            switch(option) {
                case 1:
                    printf("Enter Candidate ID: ");
                    scanf("%d", &choice);
                    for(i = 0; i < 100; i++) {
                        if(candidates[i].ID == choice) {
                            candidates[i].Votes++;
                            printf("Vote for %s has been counted.\n", candidates[i].Name);
                            break;
                        }
                    }
                    break;
                case 2:
                    printf("Thanks for voting. Exiting...\n");
                    break;
            }
            break;
        case 3:
            for(i = 0; i < 100; i++) {
                printf("%d. %s (%d) - %d Votes\n", i+1, candidates[i].Name, candidates[i].Age, candidates[i].Votes);
            }
            break;
        case 4:
            printf("Thanks for using Electronic Voting System. Exiting...\n");
            break;
        default:
            printf("Invalid option. Exiting...\n");
            break;
    }
    return 0;
}