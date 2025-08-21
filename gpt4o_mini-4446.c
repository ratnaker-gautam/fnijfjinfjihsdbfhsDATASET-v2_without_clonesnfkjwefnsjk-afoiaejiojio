//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_WORKOUTS 100
#define MAX_NAME_LEN 50
#define MAX_TYPE_LEN 30

typedef struct {
    char type[MAX_TYPE_LEN];
    int duration; // in minutes
    int calories; // calories burned
    time_t date;
} Workout;

typedef struct {
    char name[MAX_NAME_LEN];
    Workout workouts[MAX_WORKOUTS];
    int workout_count;
} User;

User users[MAX_USERS];
int user_count = 0;

void add_user(const char *name) {
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].name, name);
        users[user_count].workout_count = 0;
        user_count++;
        printf("User '%s' added successfully!\n", name);
    } else {
        printf("User limit reached, cannot add more users.\n");
    }
}

void log_workout(const char *user_name, const char *type, int duration, int calories) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].name, user_name) == 0) {
            if (users[i].workout_count < MAX_WORKOUTS) {
                Workout new_workout;
                strcpy(new_workout.type, type);
                new_workout.duration = duration;
                new_workout.calories = calories;
                new_workout.date = time(NULL);
                
                users[i].workouts[users[i].workout_count] = new_workout;
                users[i].workout_count++;
                printf("Workout logged for user '%s'.\n", user_name);
            } else {
                printf("Workout limit reached for user '%s'.\n", user_name);
            }
            return;
        }
    }
    printf("User '%s' not found.\n", user_name);
}

void show_workouts(const char *user_name) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].name, user_name) == 0) {
            printf("Workouts for user '%s':\n", user_name);
            for (int j = 0; j < users[i].workout_count; j++) {
                char date_str[26];
                ctime_r(&users[i].workouts[j].date, date_str);
                date_str[strlen(date_str) - 1] = '\0';  // Remove newline
                printf("  - %s: %d minutes, %d calories (on %s)\n",
                    users[i].workouts[j].type,
                    users[i].workouts[j].duration,
                    users[i].workouts[j].calories,
                    date_str);
            }
            return;
        }
    }
    printf("User '%s' not found.\n", user_name);
}

void summarize_user(const char *user_name) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].name, user_name) == 0) {
            int total_calories = 0;
            int total_duration = 0;

            for (int j = 0; j < users[i].workout_count; j++) {
                total_calories += users[i].workouts[j].calories;
                total_duration += users[i].workouts[j].duration;
            }

            printf("Summary for user '%s':\n", user_name);
            printf("  Total workouts: %d\n", users[i].workout_count);
            printf("  Total duration: %d minutes\n", total_duration);
            printf("  Total calories burned: %d\n", total_calories);
            return;
        }
    }
    printf("User '%s' not found.\n", user_name);
}

int main() {
    char command[256];
    
    printf("Welcome to the Decentralized Fitness Tracker!\n");
    
    while (1) {
        printf("\nEnter command (add_user, log_workout, show_workouts, summarize_user, exit): ");
        fgets(command, sizeof(command), stdin);
        strtok(command, "\n"); // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strncmp(command, "add_user", 8) == 0) {
            char name[MAX_NAME_LEN];
            sscanf(command + 9, "%s", name);
            add_user(name);
        } else if (strncmp(command, "log_workout", 12) == 0) {
            char user_name[MAX_NAME_LEN], type[MAX_TYPE_LEN];
            int duration, calories;
            sscanf(command + 13, "%s %s %d %d", user_name, type, &duration, &calories);
            log_workout(user_name, type, duration, calories);
        } else if (strncmp(command, "show_workouts", 13) == 0) {
            char user_name[MAX_NAME_LEN];
            sscanf(command + 14, "%s", user_name);
            show_workouts(user_name);
        } else if (strncmp(command, "summarize_user", 15) == 0) {
            char user_name[MAX_NAME_LEN];
            sscanf(command + 16, "%s", user_name);
            summarize_user(user_name);
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    printf("Thank you for using the Decentralized Fitness Tracker. Goodbye!\n");
    return 0;
}