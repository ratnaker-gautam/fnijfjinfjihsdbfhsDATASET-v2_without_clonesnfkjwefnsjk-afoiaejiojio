//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char voterName[NAME_LENGTH];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters = 0, totalCandidates = 0;

void declareCandidates() {
    strcpy(candidates[0].name, "Sir Lancelot");
    strcpy(candidates[1].name, "Lady Guinevere");
    strcpy(candidates[2].name, "Sir Gawain");
    strcpy(candidates[3].name, "Dame Eleanora");
    strcpy(candidates[4].name, "Sir Tristan");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
    totalCandidates = MAX_CANDIDATES;
}

void registerVoter() {
    if (totalVoters >= MAX_VOTERS) {
        printf("Alas! The village is full of voters.\n");
        return;
    }

    printf("Enter your noble name: ");
    scanf("%s", voters[totalVoters].voterName);
    voters[totalVoters].hasVoted = 0;
    totalVoters++;
    printf("Welcome, %s! You are now registered to cast your vote.\n", voters[totalVoters - 1].voterName);
}

void castVote() {
    char voterName[NAME_LENGTH];
    printf("Please enter your noble name to cast your vote: ");
    scanf("%s", voterName);

    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voterName, voters[i].voterName) == 0 && voters[i].hasVoted == 0) {
            printf("Whom dost thou wish to vote for?\n");
            for (int j = 0; j < totalCandidates; j++) {
                printf("%d. %s\n", j + 1, candidates[j].name);
            }

            int vote;
            printf("Enter the number of thy choice (1 to %d): ", totalCandidates);
            scanf("%d", &vote);

            if (vote > 0 && vote <= totalCandidates) {
                candidates[vote - 1].votes++;
                voters[i].hasVoted = 1;
                printf("Thy vote hath been cast for %s! May fortune favor thy choice.\n", candidates[vote - 1].name);
            } else {
                printf("Alas! That is not a valid choice.\n");
            }
            return;
        }
    }
    printf("Thou art either not registered or hast already cast thy vote!\n");
}

void tallyVotes() {
    printf("\n--- The Great Vote Tally ---\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%s hath received %d votes.\n", candidates[i].name, candidates[i].votes);
    }
}

void announceWinner() {
    int maxVotes = 0, winnerIndex = 0;
    for (int i = 0; i < totalCandidates; i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            winnerIndex = i;
        }
    }
    printf("\nThe village doth proclaim %s as the new Lord of the Realm with %d votes!\n", candidates[winnerIndex].name, maxVotes);
}

int main() {
    declareCandidates();

    while (1) {
        printf("\n--- Village Electronic Voting System ---\n");
        printf("1. Register to Vote\n");
        printf("2. Cast Vote\n");
        printf("3. Tally Votes\n");
        printf("4. Announce Winner\n");
        printf("5. Exit\n");
        printf("Choose thy destiny (1-5): ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                castVote();
                break;
            case 3:
                tallyVotes();
                break;
            case 4:
                announceWinner();
                break;
            case 5:
                printf("Fare thee well! Until we meet again.\n");
                exit(0);
            default:
                printf("Nay! That is not a valid choice.\n");
        }
    }
    return 0;
}