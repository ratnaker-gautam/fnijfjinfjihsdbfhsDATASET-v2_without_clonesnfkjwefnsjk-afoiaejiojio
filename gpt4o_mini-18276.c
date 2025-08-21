//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ATTEMPTS 3
#define MAX_USERS 5
#define USERNAME_LENGTH 20
#define PASSWORD_LENGTH 20

typedef struct {
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    int failed_attempts;
    time_t last_attempt_time;
} User;

User user_db[MAX_USERS];
int user_count = 0;

void init_users() {
    strcpy(user_db[0].username, "alice");
    strcpy(user_db[0].password, "happy123");
    user_db[0].failed_attempts = 0;

    strcpy(user_db[1].username, "bob");
    strcpy(user_db[1].password, "secure456");
    user_db[1].failed_attempts = 0;

    strcpy(user_db[2].username, "eve");
    strcpy(user_db[2].password, "joyful789");
    user_db[2].failed_attempts = 0;

    user_count = 3;
}

int check_user(const char* username, const char* password) {
    for (int i = 0; i < user_count; i++) {
        // Happy Celebration: Match Found!
        if (strcmp(user_db[i].username, username) == 0) {
            if (strcmp(user_db[i].password, password) == 0) {
                printf("🎉 Welcome, %s! Login Successful! 🎉\n", username);
                user_db[i].failed_attempts = 0; // Reset failed attempts on successful login
                return 1;
            } else {
                user_db[i].failed_attempts++;
                user_db[i].last_attempt_time = time(NULL);
                
                // Alert for failed attempts
                printf("🔒 Incorrect password for %s! Attempt %d/%d.\n", username, user_db[i].failed_attempts, MAX_ATTEMPTS);
                
                if (user_db[i].failed_attempts >= MAX_ATTEMPTS) {
                    printf("🚨 Intrusion Alert: %s has been locked out due to too many failed attempts! 🚨\n", username);
                }
                return 0;
            }
        }
    }
    
    printf("🙈 Username %s not found! Please try again! 🙈\n", username);
    return 0;
}

void log_attempt(const char* username, const char* outcome) {
    FILE* log_file = fopen("attempts_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "User: %s - Outcome: %s - Time: %s", username, outcome, ctime(&(time_t){time(NULL)}));
        fclose(log_file);
    } else {
        printf("📝 Unable to log the attempt!\n");
    }
}

void user_login() {
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];

    printf("👉 Please enter your username: ");
    scanf("%s", username);
    printf("👉 Please enter your password: ");
    scanf("%s", password);
    
    if (check_user(username, password)) {
        log_attempt(username, "Success");
    } else {
        log_attempt(username, "Failed");
    }
}

int main() {
    printf("🌟 Welcome to the Happy Intrusion Detection System! 🌟\n");

    init_users(); // Initialize user database

    while (1) {
        user_login(); // Prompt for user login
        
        char continue_choice;
        printf("😊 Would you like to try logging in again? (y/n): ");
        scanf(" %c", &continue_choice);
        
        if (continue_choice != 'y') {
            printf("🌈 Thank you for using the Happy IDS! Have a delightful day! 🌈\n");
            break; // Exit the loop
        }
    }

    return 0;
}