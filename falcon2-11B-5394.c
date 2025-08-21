//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10
#define MAX_OPTIONS 5

typedef struct {
    char candidate_name[50];
    int candidate_id;
} Candidate;

typedef struct {
    char voter_name[50];
    int voter_id;
    int selected_candidate;
} Voter;

int main() {
    srand(time(NULL));
    
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int num_candidates = 0;
    int num_voters = 0;
    
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].candidate_id = rand() % MAX_OPTIONS;
        strncpy(candidates[i].candidate_name, "Candidate #", 10);
        strncat(candidates[i].candidate_name, "%d", 2);
        printf("%s\n", candidates[i].candidate_name);
        num_candidates++;
    }
    
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voter_id = rand() % num_candidates;
        strncpy(voters[i].voter_name, "Voter #", 8);
        strncat(voters[i].voter_name, "%d", 2);
        printf("%s: ", voters[i].voter_name);
        
        for (int j = 0; j < MAX_OPTIONS; j++) {
            if (voters[i].voter_id == candidates[j].candidate_id) {
                printf("%s\n", candidates[j].candidate_name);
            } else {
                printf(" ");
            }
        }
        printf("\n");
        num_voters++;
    }
    
    printf("\n\n");
    
    for (int i = 0; i < MAX_VOTERS; i++) {
        int winner_candidate = 0;
        int max_votes = 0;
        
        for (int j = 0; j < MAX_OPTIONS; j++) {
            if (voters[i].voter_id == candidates[j].candidate_id) {
                if (voters[i].selected_candidate > max_votes) {
                    winner_candidate = j;
                    max_votes = voters[i].selected_candidate;
                }
            }
        }
        
        printf("%s voted for %s with %d votes\n", voters[i].voter_name, candidates[winner_candidate].candidate_name, max_votes);
    }
    
    return 0;
}