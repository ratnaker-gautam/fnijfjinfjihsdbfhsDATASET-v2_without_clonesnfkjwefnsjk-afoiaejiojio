//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Create a silly election with very serious candidates
typedef struct {
    char *name;
    char *party;
    char *platform;
    int vote_count;
} candidate;

candidate candidates[] = {
    { "Dr. McQuack", "Quack Party", "More fun for everyone!", 0 },
    { "Donald Duck", "Independent", "Everything's a joke!", 0 },
    { "Mickey Mouse", "Dream Big Party", "Dreams do come true!", 0 },
    { "Bugs Bunny", "Looney Tunes Party", "What's up, doc?", 0 },
    { "Elmer Fudd", "Fudd Party", "Be vewy, vewy quiet!", 0 },
};

// Print a silly intro to the election
void print_intro() {
    printf("Welcome to the most ridiculous election ever!\n");
    printf("These fine candidates are vying for your vote:\n\n");

    for (int i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
        printf("%s (%s): %s\n", candidates[i].name, candidates[i].party, candidates[i].platform);
    }
}

// Generate a random vote for one of the candidates
int generate_vote() {
    srand(time(NULL));
    return rand() % (sizeof(candidates) / sizeof(candidates[0]));
}

// Process the vote and update the vote count of the winning candidate
void process_vote(int vote) {
    candidates[vote].vote_count++;
}

// Get the index of the winning candidate
int get_winner() {
    int max_votes = candidates[0].vote_count;
    int winner = 0;

    for (int i = 1; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
        if (candidates[i].vote_count > max_votes) {
            max_votes = candidates[i].vote_count;
            winner = i;
        }
    }

    return winner;
}

// Print the election results in a silly way
void print_results(int winner) {
    printf("\nAnd the winner is... drumroll please...\n");
    printf("%s (%s)!\n", candidates[winner].name, candidates[winner].party);
    printf("Congratulations, %s! May your reign be filled with laughter and quacking.\n", candidates[winner].name);
}

// Main function to run the election
int main() {
    print_intro();

    // Generate a random vote from each candidate
    for (int i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
        process_vote(generate_vote());
    }

    // Get the index of the winning candidate
    int winner = get_winner();

    // Print the election results
    print_results(winner);

    return 0;
}