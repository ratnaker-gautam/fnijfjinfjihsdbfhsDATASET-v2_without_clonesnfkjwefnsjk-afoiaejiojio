//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_SONGS 100
#define MAX_NUM_ALBUMS 50
#define MAX_NUM_ARTISTS 100
#define MAX_NUM_GENRES 50
#define MAX_NUM_PLAYLISTS 50
#define MAX_NUM_SONGS_IN_PLAYLIST 100
#define MAX_NUM_SONGS_IN_ALBUM 20
#define MAX_NUM_SONGS_IN_ARTIST 50

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    char genre[100];
    int duration;
} Song;

typedef struct {
    char name[100];
    Song songs[MAX_NUM_SONGS_IN_ALBUM];
    int numSongs;
} Album;

typedef struct {
    char name[100];
    Song songs[MAX_NUM_SONGS_IN_ARTIST];
    int numSongs;
} Artist;

typedef struct {
    char name[100];
    Song songs[MAX_NUM_SONGS_IN_PLAYLIST];
    int numSongs;
} Playlist;

typedef struct {
    char name[100];
    int numPlaylists;
    Playlist playlists[MAX_NUM_PLAYLISTS];
} User;

int main() {
    User user;
    user.numPlaylists = 0;

    char choice;
    while(1) {
        printf("\nMusic Library Management System\n");
        printf("1. Create User\n2. Login\n3. Exit\n");
        scanf("%c", &choice);

        switch(choice) {
            case '1':
                createUser(&user);
                break;
            case '2':
                login(&user);
                break;
            case '3':
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

void createUser(User* user) {
    printf("\nEnter username: ");
    scanf("%s", user->name);

    printf("\nUser created successfully!\n");
}

void login(User* user) {
    printf("\nEnter username: ");
    char username[100];
    scanf("%s", username);

    if(strcmp(username, user->name) == 0) {
        printf("\nLogin successful!\n");
    } else {
        printf("\nInvalid username!\n");
    }
}