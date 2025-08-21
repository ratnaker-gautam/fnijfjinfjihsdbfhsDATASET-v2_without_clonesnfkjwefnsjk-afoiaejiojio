//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_OPTIONS 10
#define MAX_VOTE_LEN 20

typedef struct {
    int id;
    char name[20];
    int votes[MAX_OPTIONS];
} Voter;

typedef struct {
    char name[20];
    int votes;
} Option;

typedef struct {
    Option options[MAX_OPTIONS];
    int num_options;
} Vote;

int main() {
    Voter voters[MAX_VOTERS];
    int num_voters = 0;
    char voter_name[20];
    int choice;

    // Read voter names
    printf("Enter voter names: ");
    while (fgets(voter_name, sizeof(voter_name), stdin)!= NULL) {
        voters[num_voters].id = num_voters;
        strcpy(voters[num_voters].name, voter_name);
        num_voters++;
    }
    printf("Enter number of options: ");
    int num_options = 0;
    while (scanf("%d", &num_options)!= EOF) {
        if (num_options > MAX_OPTIONS) {
            printf("Error: Too many options.\n");
            break;
        }
        else {
            num_options++;
        }
    }
    printf("Enter option names: ");
    Option options[MAX_OPTIONS];
    int num_options_read = 0;
    while (num_options_read < num_options) {
        Option* option = &options[num_options_read];
        while (scanf("%s", option->name)!= EOF) {
            if (strlen(option->name) > MAX_VOTE_LEN) {
                printf("Error: Option name too long.\n");
                break;
            }
            else {
                num_options_read++;
            }
        }
    }

    // Cast votes
    int num_votes = 0;
    printf("Enter number of votes: ");
    while (scanf("%d", &num_votes)!= EOF) {
        Vote vote;
        int option_index;
        for (int i = 0; i < num_voters; i++) {
            printf("Enter vote for voter %d: ", i + 1);
            scanf("%d", &choice);
            option_index = -1;
            for (int j = 0; j < num_options; j++) {
                if (choice == j + 1) {
                    option_index = j;
                    break;
                }
            }
            if (option_index == -1) {
                printf("Error: Invalid choice.\n");
            }
            else {
                voters[i].votes[option_index]++;
            }
        }
        printf("Vote cast: ");
        for (int i = 0; i < num_options; i++) {
            printf("%s: %d\t", options[i].name, voters[i].votes[i]);
        }
        printf("\n");
    }

    // Print results
    printf("Results:\n");
    for (int i = 0; i < num_options; i++) {
        printf("%s: %d\n", options[i].name, options[i].votes);
    }

    return 0;
}