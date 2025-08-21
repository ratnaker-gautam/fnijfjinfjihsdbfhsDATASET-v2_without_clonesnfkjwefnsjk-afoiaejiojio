//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    // Array of candidate names
    char candidates[3][10] = {"Candidate A", "Candidate B", "Candidate C"};
    // Array of votes
    int votes[3] = {0, 0, 0};
    // Array of IDs
    char ids[3][10] = {"ID1", "ID2", "ID3"};
    // Array of passwords
    char passwords[3][10] = {"PASSWORD1", "PASSWORD2", "PASSWORD3"};
    // Number of voters
    int numVotes = 0;

    // Function to check if ID and password are valid
    int isValidID(char id[10])
    {
        if (strcmp(id, ids[0]) == 0 && strcmp(passwords[0], id) == 0)
            return 1;
        else if (strcmp(id, ids[1]) == 0 && strcmp(passwords[1], id) == 0)
            return 1;
        else if (strcmp(id, ids[2]) == 0 && strcmp(passwords[2], id) == 0)
            return 1;
        else
            return 0;
    }

    // Function to vote for a candidate
    void vote(int candidate)
    {
        if (candidate >= 0 && candidate < 3)
        {
            votes[candidate]++;
            printf("Vote registered for %s\n", candidates[candidate]);
            numVotes++;
        }
        else
            printf("Invalid candidate\n");
    }

    // Function to display results
    void displayResults()
    {
        printf("Total votes: %d\n", numVotes);
        printf("Results:\n");
        for (int i = 0; i < 3; i++)
        {
            printf("%s: %d\n", candidates[i], votes[i]);
        }
    }

    // Main loop
    while (1)
    {
        int id[10];
        char password[10];
        printf("Enter your ID: ");
        fgets(id, 10, stdin);
        id[strcspn(id, "\n")] = '\0';
        if (isValidID(id))
        {
            printf("Enter your password: ");
            fgets(password, 10, stdin);
            password[strcspn(password, "\n")] = '\0';
            if (strcmp(password, passwords[0]) == 0)
            {
                printf("Welcome, ID1!\n");
                vote(-1);
                vote(1);
                vote(2);
            }
            else if (strcmp(password, passwords[1]) == 0)
            {
                printf("Welcome, ID2!\n");
                vote(0);
                vote(1);
                vote(2);
            }
            else if (strcmp(password, passwords[2]) == 0)
            {
                printf("Welcome, ID3!\n");
                vote(0);
                vote(1);
                vote(2);
            }
            else
            {
                printf("Invalid password\n");
            }
        }
        else
        {
            printf("Invalid ID\n");
        }

        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}