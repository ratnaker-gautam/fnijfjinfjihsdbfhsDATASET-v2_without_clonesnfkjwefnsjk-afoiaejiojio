//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int is_admin;
} User;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

User users[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];
int num_users = 0;
int num_candidates = 0;

void add_user(char* name, char* password) {
    strcpy(users[num_users].name, name);
    strcpy(users[num_users].password, password);
    users[num_users].is_admin = 0;
    num_users++;
}

int login(char* name, char* password) {
    int i;
    for (i = 0; i < num_users; i++) {
        if (strcmp(users[i].name, name) == 0 && strcmp(users[i].password, password) == 0) {
            return i;
        }
    }
    return -1;
}

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void vote(int user_id, int candidate_id) {
    candidates[candidate_id].votes++;
}

void print_results() {
    int i;
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add users
    add_user("Alice", "password1");
    add_user("Bob", "password2");
    add_user("Charlie", "password3");

    // Add candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Vote
    vote(0, 0);
    vote(1, 1);
    vote(2, 2);

    // Print results
    print_results();

    return 0;
}