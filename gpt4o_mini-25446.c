//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 50
#define MAX_DATA_LENGTH 200

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char profile_data[MAX_DATA_LENGTH];
    int access_level; // 0: commoner, 1: hacker, 2: corporate
} User;

typedef struct {
    User users[MAX_USERS];
    int user_count;
} Database;

void init_database(Database *db) {
    db->user_count = 0;
}

void add_user(Database *db, const char *name, const char *data, int access_level) {
    if (db->user_count >= MAX_USERS) {
        printf("Database is full! Cannot add more users.\n");
        return;
    }
    
    User new_user;
    new_user.id = db->user_count + 1;
    strncpy(new_user.name, name, MAX_NAME_LENGTH);
    strncpy(new_user.profile_data, data, MAX_DATA_LENGTH);
    new_user.access_level = access_level;

    db->users[db->user_count] = new_user;
    db->user_count++;

    printf("New user added: %s, Access Level: %d\n", name, access_level);
}

void view_users(Database *db) {
    printf("User List:\n");
    for (int i = 0; i < db->user_count; i++) {
        printf("ID: %d | Name: %s | Access Level: %d\n",
               db->users[i].id,
               db->users[i].name,
               db->users[i].access_level);
    }
}

void hack_user(Database *db, int user_id) {
    if (user_id < 1 || user_id > db->user_count) {
        printf("Invalid user ID for hacking!\n");
        return;
    }
    
    User *target = &db->users[user_id - 1];
    printf("Hacking user: %s...\n", target->name);
    int success = rand() % 2; // Simulate success/failure with random number

    if (success) {
        printf("Hack successful! User data: %s\n", target->profile_data);
    } else {
        printf("Hack failed! Security protocols activated!\n");
    }
}

void simulate_cyber_attack(Database *db) {
    // Simulated attack on multiple users
    printf("Initiating cyber attack on database...\n");
    for (int i = 0; i < db->user_count; i++) {
        hack_user(db, db->users[i].id);
        sleep(1); // Slow down the hacking simulation for realism
    }
}

void print_welcome_message() {
    printf("**********************************\n");
    printf("* Welcome to the Cyberpunk Database *\n");
    printf("**********************************\n");
}

void print_help() {
    printf("Available commands:\n");
    printf("1. add <name> <profile_data> <access_level>\n");
    printf("2. view\n");
    printf("3. hack <user_id>\n");
    printf("4. attack\n");
    printf("5. help\n");
    printf("6. exit\n");
}

int main() {
    Database db;
    init_database(&db);
    
    srand(time(NULL)); // Seed for random hacking success/failure

    print_welcome_message();
    print_help();

    char command[MAX_DATA_LENGTH];
    while (1) {
        printf("> ");
        fgets(command, MAX_DATA_LENGTH, stdin);
        char *token = strtok(command, " \n");

        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            char name[MAX_NAME_LENGTH];
            char profile_data[MAX_DATA_LENGTH];
            int access_level;

            token = strtok(NULL, " \n");
            strcpy(name, token);
            token = strtok(NULL, " \n");
            strcpy(profile_data, token);
            token = strtok(NULL, " \n");
            access_level = atoi(token);

            add_user(&db, name, profile_data, access_level);
        } else if (strcmp(token, "view") == 0) {
            view_users(&db);
        } else if (strcmp(token, "hack") == 0) {
            token = strtok(NULL, " \n");
            int user_id = atoi(token);
            hack_user(&db, user_id);
        } else if (strcmp(token, "attack") == 0) {
            simulate_cyber_attack(&db);
        } else if (strcmp(token, "help") == 0) {
            print_help();
        } else if (strcmp(token, "exit") == 0) {
            printf("Shutting down...\n");
            break;
        } else {
            printf("Unknown command: %s\n", token);
        }
    }

    return 0;
}