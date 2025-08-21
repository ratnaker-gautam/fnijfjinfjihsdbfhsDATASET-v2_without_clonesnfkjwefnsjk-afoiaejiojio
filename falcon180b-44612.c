//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: peaceful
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
    int vote_count;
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

int authenticate_user(char* name, char* password) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].name, name) == 0 && strcmp(users[i].password, password) == 0) {
            return i;
        }
    }
    return -1; // User not found
}

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].vote_count = 0;
    num_candidates++;
}

int main() {
    add_user("admin", "password");
    int admin_index = authenticate_user("admin", "password");

    while (1) {
        printf("Enter username: ");
        char username[MAX_NAME_LENGTH];
        scanf("%s", username);

        int user_index = authenticate_user(username, "");
        if (user_index == -1) {
            printf("Invalid username or password.\n");
            continue;
        }

        if (users[user_index].is_admin == 0) {
            printf("You are not an admin.\n");
            continue;
        }

        printf("Enter candidate name: ");
        char candidate_name[MAX_NAME_LENGTH];
        scanf("%s", candidate_name);

        int candidate_index = -1;
        for (int i = 0; i < num_candidates; i++) {
            if (strcmp(candidates[i].name, candidate_name) == 0) {
                candidate_index = i;
                break;
            }
        }

        if (candidate_index == -1) {
            add_candidate(candidate_name);
            candidate_index = num_candidates - 1;
        }

        candidates[candidate_index].vote_count++;
        printf("Vote cast successfully.\n");
    }

    return 0;
}