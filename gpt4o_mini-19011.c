//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 5
#define MAX_MUSICS 10
#define MUSIC_NAME_LENGTH 50

typedef struct {
    char name[MUSIC_NAME_LENGTH];
    int available; // 1 for available, 0 for borrowed
} Music;

typedef struct {
    char username[30];
    Music borrowedMusics[MAX_MUSICS];
    int borrowedCount;
} User;

User users[MAX_USERS];
Music musicLibrary[MAX_MUSICS];
int musicCount = 0;

void addMusic(const char* name) {
    if (musicCount < MAX_MUSICS) {
        strcpy(musicLibrary[musicCount].name, name);
        musicLibrary[musicCount].available = 1;
        musicCount++;
        printf("Music '%s' added to the library.\n", name);
    } else {
        printf("Music library is full!\n");
    }
}

void viewLibrary() {
    printf("\nMusic Library:\n");
    for (int i = 0; i < musicCount; i++) {
        printf("%s - %s\n", musicLibrary[i].name, musicLibrary[i].available ? "Available" : "Borrowed");
    }
}

void borrowMusic(User *user) {
    char musicName[MUSIC_NAME_LENGTH];
    printf("Enter the music name to borrow: ");
    scanf("%s", musicName);
    
    for (int i = 0; i < musicCount; i++) {
        if (strcmp(musicLibrary[i].name, musicName) == 0 && musicLibrary[i].available) {
            musicLibrary[i].available = 0;
            user->borrowedMusics[user->borrowedCount] = musicLibrary[i];
            user->borrowedCount++;
            printf("You have borrowed '%s'.\n", musicLibrary[i].name);
            return;
        }
    }
    printf("Music not available or does not exist.\n");
}

void returnMusic(User *user) {
    char musicName[MUSIC_NAME_LENGTH];
    printf("Enter the music name to return: ");
    scanf("%s", musicName);
    
    for (int i = 0; i < user->borrowedCount; i++) {
        if (strcmp(user->borrowedMusics[i].name, musicName) == 0) {
            user->borrowedMusics[i].available = 1;
            musicLibrary[i].available = 1; // Mark as available in the library
            user->borrowedCount--;
            printf("You have returned '%s'.\n", musicName);
            return;
        }
    }
    printf("You do not have this music borrowed.\n");
}

void printUserBorrowedMusics(User *user) {
    printf("Borrowed Musics by %s:\n", user->username);
    for (int i = 0; i < user->borrowedCount; i++) {
        printf("%s\n", user->borrowedMusics[i].name);
    }
}

int main() {
    int choice, userIndex = -1;
    
    // Add predefined musics to the library
    addMusic("SongA");
    addMusic("SongB");
    addMusic("SongC");

    while (1) {
        printf("\n--- Music Library Management System ---\n");
        printf("1. Register User\n");
        printf("2. Log In\n");
        printf("3. View Library\n");
        printf("4. Borrow Music\n");
        printf("5. Return Music\n");
        printf("6. View Borrowed Musics\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if(userIndex >= MAX_USERS - 1) {
                    printf("User limit reached.\n");
                } else {
                    userIndex++;
                    printf("Enter username: ");
                    scanf("%s", users[userIndex].username);
                    users[userIndex].borrowedCount = 0;
                    printf("User %s registered successfully.\n", users[userIndex].username);
                }
                break;
            case 2:
                if(userIndex < 0) {
                    printf("No users registered!\n");
                } else {
                    printf("Enter username: ");
                    char userName[30];
                    scanf("%s", userName);
                    
                    int found = 0;
                    for (int i = 0; i <= userIndex; i++) {
                        if (strcmp(users[i].username, userName) == 0) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) {
                        printf("Logged in as %s\n", userName);
                    } else {
                        printf("User not found!\n");
                    }
                }
                break;
            case 3:
                viewLibrary();
                break;
            case 4:
                if(userIndex >= 0) {
                    borrowMusic(&users[userIndex]);
                } else {
                    printf("Please log in first!\n");
                }
                break;
            case 5:
                if(userIndex >= 0) {
                    returnMusic(&users[userIndex]);
                } else {
                    printf("Please log in first!\n");
                }
                break;
            case 6:
                if(userIndex >= 0) {
                    printUserBorrowedMusics(&users[userIndex]);
                } else {
                    printf("Please log in first!\n");
                }
                break;
            case 0:
                printf("Exiting the system...\n");
                return 0;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
  
    return 0;
}