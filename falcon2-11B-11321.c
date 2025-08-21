//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// struct for a song
typedef struct {
    char name[100];
    char artist[100];
    char album[100];
    int isFavorite;
} Song;

// struct for an artist
typedef struct {
    char name[100];
    Song songs[100];
} Artist;

// struct for an album
typedef struct {
    char name[100];
    Song songs[100];
} Album;

// struct for a user
typedef struct {
    char name[100];
    Song favoriteSongs[100];
    Album createdAlbums[100];
} User;

// linked list for songs
typedef struct {
    Song data;
    struct songList *next;
} SongList;

// linked list for artists
typedef struct {
    Artist data;
    struct artistList *next;
} ArtistList;

// linked list for albums
typedef struct {
    Album data;
    struct albumList *next;
} AlbumList;

// linked list for users
typedef struct {
    User data;
    struct userList *next;
} UserList;

// function to add a song to the library
void addSong(SongList **head, Song song) {
    SongList *newSong = (SongList*)malloc(sizeof(SongList));
    newSong->data = song;
    newSong->next = (*head);
    (*head) = newSong;
}

// function to add an artist to the library
void addArtist(ArtistList **head, Artist artist) {
    ArtistList *newArtist = (ArtistList*)malloc(sizeof(ArtistList));
    newArtist->data = artist;
    newArtist->next = (*head);
    (*head) = newArtist;
}

// function to add an album to the library
void addAlbum(AlbumList **head, Album album) {
    AlbumList *newAlbum = (AlbumList*)malloc(sizeof(AlbumList));
    newAlbum->data = album;
    newAlbum->next = (*head);
    (*head) = newAlbum;
}

// function to add a user to the library
void addUser(UserList **head, User user) {
    UserList *newUser = (UserList*)malloc(sizeof(UserList));
    newUser->data = user;
    newUser->next = (*head);
    (*head) = newUser;
}

// function to search for a song by name
Song* searchSong(SongList *head, char *name) {
    SongList *current = head;
    while (current!= NULL) {
        if (strcmp(current->data.name, name) == 0) {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}

// function to search for an artist by name
Artist* searchArtist(ArtistList *head, char *name) {
    ArtistList *current = head;
    while (current!= NULL) {
        if (strcmp(current->data.name, name) == 0) {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}

// function to search for an album by name
Album* searchAlbum(AlbumList *head, char *name) {
    AlbumList *current = head;
    while (current!= NULL) {
        if (strcmp(current->data.name, name) == 0) {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}

// function to search for a user by name
User* searchUser(UserList *head, char *name) {
    UserList *current = head;
    while (current!= NULL) {
        if (strcmp(current->data.name, name) == 0) {
            return &(current->data);
        }
        current = current->next;
    }
    return NULL;
}

// function to display all the songs in the library
void displaySongs(SongList *head) {
    SongList *current = head;
    while (current!= NULL) {
        printf("%s - %s - %s\n", current->data.name, current->data.artist, current->data.album);
        current = current->next;
    }
}

// main function
int main() {
    // create a linked list for songs
    SongList *head = NULL;

    // create a linked list for artists
    ArtistList *headArtist = NULL;

    // create a linked list for albums
    AlbumList *headAlbum = NULL;

    // create a linked list for users
    UserList *headUser = NULL;

    // add a song to the library
    Song song1 = {"Song 1", "Artist 1", "Album 1", 0};
    addSong(&head, song1);

    // add a song to the library
    Song song2 = {"Song 2", "Artist 2", "Album 2", 0};
    addSong(&head, song2);

    // add a song to the library
    Song song3 = {"Song 3", "Artist 3", "Album 3", 0};
    addSong(&head, song3);

    // add an artist to the library
    Artist artist1 = {"Artist 1", {song1, song2, song3}};
    addArtist(&headArtist, artist1);

    // add an artist to the library
    Artist artist2 = {"Artist 2", {song1, song2, song3}};
    addArtist(&headArtist, artist2);

    // add an album to the library
    Album album1 = {"Album 1", {song1, song2, song3}};
    addAlbum(&headAlbum, album1);

    // add an album to the library
    Album album2 = {"Album 2", {song1, song2, song3}};
    addAlbum(&headAlbum, album2);

    // add a user to the library
    User user1 = {"User 1", {song1, song2, song3}, {album1, album2}};
    addUser(&headUser, user1);

    // display all the songs in the library
    displaySongs(head);

    // search for a song by name
    Song *song = searchSong(head, "Song 1");
    if (song!= NULL) {
        printf("Found song %s - %s - %s\n", song->name, song->artist, song->album);
    } else {
        printf("Song not found\n");
    }

    // search for an artist by name
    Artist *artist = searchArtist(headArtist, "Artist 1");
    if (artist!= NULL) {
        printf("Found artist %s\n", artist->name);
    } else {
        printf("Artist not found\n");
    }

    // search for an album by name
    Album *album = searchAlbum(headAlbum, "Album 1");
    if (album!= NULL) {
        printf("Found album %s\n", album->name);
    } else {
        printf("Album not found\n");
    }

    // search for a user by name
    User *user = searchUser(headUser, "User 1");
    if (user!= NULL) {
        printf("Found user %s\n", user->name);
    } else {
        printf("User not found\n");
    }

    return 0;
}