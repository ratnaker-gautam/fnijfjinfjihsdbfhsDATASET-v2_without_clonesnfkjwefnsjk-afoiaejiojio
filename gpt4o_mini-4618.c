//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 32
#define FILE_CONTENT_LENGTH 256
#define MAX_USERS 10

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    time_t created_at;
    time_t modified_at;
    int is_encrypted;
} File;

typedef struct {
    char username[FILENAME_LENGTH];
    File files[MAX_FILES];
    int file_count;
} User;

User users[MAX_USERS];
int user_count = 0;

void create_user(char *username) {
    if (user_count >= MAX_USERS) {
        printf("User limit reached. Cannot create new user.\n");
        return;
    }
    
    strcpy(users[user_count].username, username);
    users[user_count].file_count = 0;
    user_count++;
    printf("User %s created successfully!\n", username);
}

void create_file(User *user, char *filename, char *content, int encrypt) {
    if (user->file_count >= MAX_FILES) {
        printf("File limit reached for user %s. Cannot create new file.\n", user->username);
        return;
    }
    
    strcpy(user->files[user->file_count].name, filename);
    strcpy(user->files[user->file_count].content, content);
    user->files[user->file_count].created_at = time(NULL);
    user->files[user->file_count].modified_at = time(NULL);
    user->files[user->file_count].is_encrypted = encrypt;
    user->file_count++;
    
    printf("File %s created successfully!\n", filename);
}

void display_files(User *user) {
    printf("Files for user %s:\n", user->username);
    for (int i = 0; i < user->file_count; i++) {
        printf("File: %s | Encrypted: %s | Created: %s | Modified: %s\n",
               user->files[i].name, 
               user->files[i].is_encrypted ? "Yes" : "No",
               ctime(&user->files[i].created_at),
               ctime(&user->files[i].modified_at));
    }
}

void modify_file(User *user, char *filename, char *new_content) {
    for (int i = 0; i < user->file_count; i++) {
        if (strcmp(user->files[i].name, filename) == 0) {
            strcpy(user->files[i].content, new_content);
            user->files[i].modified_at = time(NULL);
            printf("File %s modified successfully!\n", filename);
            return;
        }
    }
    printf("File %s not found!\n", filename);
}

void encrypt_file(User *user, char *filename) {
    for (int i = 0; i < user->file_count; i++) {
        if (strcmp(user->files[i].name, filename) == 0) {
            user->files[i].is_encrypted = 1;
            printf("File %s encrypted successfully!\n", filename);
            return;
        }
    }
    printf("File %s not found!\n", filename);
}

void decrypt_file(User *user, char *filename) {
    for (int i = 0; i < user->file_count; i++) {
        if (strcmp(user->files[i].name, filename) == 0) {
            user->files[i].is_encrypted = 0;
            printf("File %s decrypted successfully!\n", filename);
            return;
        }
    }
    printf("File %s not found!\n", filename);
}

void delete_file(User *user, char *filename) {
    for (int i = 0; i < user->file_count; i++) {
        if (strcmp(user->files[i].name, filename) == 0) {
            for (int j = i; j < user->file_count - 1; j++) {
                user->files[j] = user->files[j + 1];
            }
            user->file_count--;
            printf("File %s deleted successfully!\n", filename);
            return;
        }
    }
    printf("File %s not found!\n", filename);
}

int main() {
    char username[FILENAME_LENGTH];
    create_user("Netrunner");

    User *current_user = &users[0]; // Assume we have one user for simplification

    create_file(current_user, "system_log.txt", "Initial log content", 0);
    create_file(current_user, "secrets.dat", "Top secret data", 1);
    display_files(current_user);
    
    modify_file(current_user, "system_log.txt", "Updated log content");
    encrypt_file(current_user, "system_log.txt");
    decrypt_file(current_user, "secrets.dat");
    display_files(current_user);
    
    delete_file(current_user, "system_log.txt");
    display_files(current_user);
    
    return 0;
}