//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ATTEMPTS 5
#define MAX_USERS 100

typedef struct {
    char username[50];
    int failed_attempts;
    time_t last_attempt_time;
} User;

User users[MAX_USERS];
int user_count = 0;

void log_failed_attempt(const char *username) {
    time_t current_time = time(NULL);
    int i;

    // Check if user already exists
    for (i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            users[i].failed_attempts++;
            users[i].last_attempt_time = current_time;
            return;
        }
    }

    // If user doesn't exist, add new user
    strncpy(users[user_count].username, username, sizeof(users[user_count].username) - 1);
    users[user_count].failed_attempts = 1;
    users[user_count].last_attempt_time = current_time;
    user_count++;
}

void detect_intrusion() {
    time_t current_time = time(NULL);
    for (int i = 0; i < user_count; i++) {
        // Check for too many failed attempts
        if (users[i].failed_attempts >= MAX_ATTEMPTS) {
            double difference = difftime(current_time, users[i].last_attempt_time);
            if (difference <= 60) { // Threshold of 60 seconds
                printf("Intrusion detected for user %s! Failed attempts: %d\n",
                       users[i].username, users[i].failed_attempts);
            }
        }
    }
}

void reset_user_activity(const char *username) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            users[i].failed_attempts = 0;
            users[i].last_attempt_time = 0;
            printf("User %s activity has been reset.\n", users[i].username);
            return;
        }
    }
    printf("User %s not found.\n", username);
}

void simulate_login_attempt(const char *username, int success) {
    if (success) {
        printf("User %s logged in successfully.\n", username);
        reset_user_activity(username);
    } else {
        printf("Failed login attempt for user %s.\n", username);
        log_failed_attempt(username);
    }
}

void print_user_activity() {
    printf("\nUser Activity Log:\n");
    for (int i = 0; i < user_count; i++) {
        printf("Username: %s, Failed Attempts: %d, Last Attempt Time: %ld\n",
               users[i].username, users[i].failed_attempts,
               users[i].last_attempt_time);
    }
}

int main() {
    simulate_login_attempt("user1", 0);
    simulate_login_attempt("user1", 0);
    simulate_login_attempt("user1", 0);
    simulate_login_attempt("user1", 0);
    simulate_login_attempt("user1", 0); // 5th failed attempt
    detect_intrusion();

    simulate_login_attempt("user2", 0);
    simulate_login_attempt("user2", 0);
    simulate_login_attempt("user2", 1); // Successful login
    print_user_activity();

    simulate_login_attempt("user1", 0); // Another failed attempt after reset
    detect_intrusion();

    return 0;
}