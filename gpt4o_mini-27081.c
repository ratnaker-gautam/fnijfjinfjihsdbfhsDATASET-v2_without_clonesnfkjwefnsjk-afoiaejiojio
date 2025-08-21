//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_USERS 10
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 255

typedef struct {
    char user[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    struct tm start_time;
    struct tm end_time;
} Appointment;

typedef struct {
    char username[MAX_NAME_LEN];
    Appointment appointments[MAX_APPOINTMENTS];
    int appointment_count;
} User;

User users[MAX_USERS];
int user_count = 0;

void print_menu() {
    printf("Appointment Scheduler\n");
    printf("1. Create Appointment\n");
    printf("2. View Appointments\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int find_user(const char *username) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return i;
        }
    }
    return -1;
}

void create_appointment(User *user) {
    if (user->appointment_count >= MAX_APPOINTMENTS) {
        printf("Maximum appointment limit reached.\n");
        return;
    }
    
    Appointment *appt = &user->appointments[user->appointment_count];
    strcpy(appt->user, user->username);
    
    printf("Enter appointment description: ");
    getchar(); // to clear newline character
    fgets(appt->description, MAX_DESC_LEN, stdin);
    appt->description[strcspn(appt->description, "\n")] = 0; // remove newline

    printf("Enter start time (YYYY MM DD HH MM): ");
    scanf("%d %d %d %d %d", &appt->start_time.tm_year, &appt->start_time.tm_mon, &appt->start_time.tm_mday,
          &appt->start_time.tm_hour, &appt->start_time.tm_min);
    appt->start_time.tm_year -= 1900; // adjust year
    appt->start_time.tm_mon -= 1; // adjust month

    printf("Enter end time (YYYY MM DD HH MM): ");
    scanf("%d %d %d %d %d", &appt->end_time.tm_year, &appt->end_time.tm_mon, &appt->end_time.tm_mday,
          &appt->end_time.tm_hour, &appt->end_time.tm_min);
    appt->end_time.tm_year -= 1900; // adjust year
    appt->end_time.tm_mon -= 1; // adjust month

    user->appointment_count++;
    printf("Appointment created successfully!\n");
}

void view_appointments(User *user) {
    if (user->appointment_count == 0) {
        printf("No appointments found.\n");
        return;
    }

    printf("Appointments for %s:\n", user->username);
    for (int i = 0; i < user->appointment_count; i++) {
        Appointment *appt = &user->appointments[i];
        char start_time[100], end_time[100];
        strftime(start_time, sizeof(start_time), "%Y-%m-%d %H:%M", &appt->start_time);
        strftime(end_time, sizeof(end_time), "%Y-%m-%d %H:%M", &appt->end_time);
        
        printf("Appointment %d: %s\n", i + 1, appt->description);
        printf("Start: %s\n", start_time);
        printf("End: %s\n", end_time);
        printf("---------------------------\n");
    }
}

void user_login() {
    char username[MAX_NAME_LEN];
    printf("Enter your username: ");
    scanf("%s", username);

    int user_index = find_user(username);
    if (user_index == -1) {
        // Register new user
        if (user_count < MAX_USERS) {
            strcpy(users[user_count].username, username);
            users[user_count].appointment_count = 0;
            user_index = user_count;
            user_count++;
        } else {
            printf("Maximum user limit reached.\n");
            return;
        }
    }

    User *current_user = &users[user_index];
    int choice;
    do {
        print_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                create_appointment(current_user);
                break;
            case 2:
                view_appointments(current_user);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 3);
}

int main() {
    user_login();
    return 0;
}