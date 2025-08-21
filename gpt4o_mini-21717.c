//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_LOGINS 10
#define MALICIOUS_USERS 5

const char *malicious_users[MALICIOUS_USERS] = {
    "malicious_user1",
    "malicious_user2",
    "hacker",
    "intruder",
    "evil_user"
};

typedef struct {
    char username[50];
    time_t login_time;
} LoginAttempt;

LoginAttempt login_attempts[MAX_LOGINS];
int login_count = 0;

void log_login_attempt(const char *username) {
    if (login_count < MAX_LOGINS) {
        strncpy(login_attempts[login_count].username, username, sizeof(login_attempts[login_count].username) - 1);
        login_attempts[login_count].login_time = time(NULL);
        login_count++;
        printf("Login attempt logged for user: %s\n", username);
    } else {
        printf("Login attempt log is full!\n");
    }
}

int is_malicious(const char *username) {
    for (int i = 0; i < MALICIOUS_USERS; i++) {
        if (strcmp(username, malicious_users[i]) == 0) {
            return 1; // True: malicious user found
        }
    }
    return 0; // False: no malicious user
}

void alert_malicious_user(const char *username) {
    printf("ALERT: Malicious login attempt detected for user: %s\n", username);
}

void simulate_logins() {
    const char *test_users[] = {
        "admin",
        "guest",
        "malicious_user1", // Malicious user for testing
        "user123",
        "hacker",          // Another malicious user for testing
        "valid_user",
        "evil_user",       // Malicious user
        "test_user",
        "malicious_user2", // Another malicious user
        "user456"
    };

    for (int i = 0; i < sizeof(test_users) / sizeof(test_users[0]); i++) {
        const char *username = test_users[i];
        log_login_attempt(username);
        
        if (is_malicious(username)) {
            alert_malicious_user(username);
        }
        
        // Simulating a small delay between logins
        sleep(1);
    }
}

void display_logins() {
    printf("\nLogin Attempts Log:\n");
    for (int i = 0; i < login_count; i++) {
        char time_buffer[26];
        ctime_r(&login_attempts[i].login_time, time_buffer);
        time_buffer[strcspn(time_buffer, "\n")] = 0; // Remove newline character
        printf("User: %s, Login Time: %s\n", login_attempts[i].username, time_buffer);
    }
}

int main() {
    printf("Starting Intrusion Detection System...\n");

    simulate_logins();
    
    display_logins();

    printf("Intrusion Detection System has finished processing.\n");
    return 0;
}