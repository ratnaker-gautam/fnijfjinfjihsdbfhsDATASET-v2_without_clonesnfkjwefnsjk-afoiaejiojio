//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_USERS 100
#define USERNAME_LEN 50
#define PASSWORD_LEN 20

typedef struct {
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    int voted;
} User;

typedef struct {
    char name[USERNAME_LEN];
    int votes;
} Candidate;

User users[MAX_USERS];
Candidate candidates[MAX_CANDIDATES];
int user_count = 0;
int candidate_count = 0;

void load_candidates() {
    strcpy(candidates[0].name, "Alice");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Bob");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Charlie");
    candidates[2].votes = 0;
    strcpy(candidates[3].name, "Diana");
    candidates[3].votes = 0;
    strcpy(candidates[4].name, "Ethan");
    candidates[4].votes = 0;
    candidate_count = MAX_CANDIDATES;
}

void register_user() {
    if (user_count >= MAX_USERS) {
        printf("User limit reached.\n");
        return;
    }
    
    User new_user;
    printf("Enter username: ");
    scanf("%s", new_user.username);
    printf("Enter password: ");
    scanf("%s", new_user.password);
    new_user.voted = 0;
    
    users[user_count++] = new_user;
    printf("Registration successful!\n");
}

int login_user(char *username, char *password) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(username, users[i].username) == 0 && strcmp(password, users[i].password) == 0) {
            return i;  // Return the index of the user
        }
    }
    return -1; // User not found
}

void cast_vote(int user_index) {
    if (users[user_index].voted) {
        printf("You have already voted!\n");
        return;
    }
    
    printf("Candidates:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    
    int choice;
    printf("Select candidate number to vote: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > candidate_count) {
        printf("Invalid choice!\n");
        return;
    }
    
    candidates[choice - 1].votes++;
    users[user_index].voted = 1;
    printf("Vote casted successfully for %s!\n", candidates[choice - 1].name);
}

void view_results() {
    printf("Voting Results:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    load_candidates();
    
    while (1) {
        int option;
        printf("\n==== Electronic Voting System ====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &option);
        
        if (option == 1) {
            register_user();
        } else if (option == 2) {
            char username[USERNAME_LEN], password[PASSWORD_LEN];
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);
            
            int user_index = login_user(username, password);
            if (user_index != -1) {
                while (1) {
                    int choice;
                    printf("\n1. Cast Vote\n");
                    printf("2. View Results\n");
                    printf("3. Logout\n");
                    printf("Select an option: ");
                    scanf("%d", &choice);
                    
                    if (choice == 1) {
                        cast_vote(user_index);
                    } else if (choice == 2) {
                        view_results();
                    } else if (choice == 3) {
                        printf("Logout successful.\n");
                        break;
                    } else {
                        printf("Invalid option!\n");
                    }
                }
            } else {
                printf("Invalid username or password.\n");
            }
        } else if (option == 3) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid option!\n");
        }
    }
    
    return 0;
}