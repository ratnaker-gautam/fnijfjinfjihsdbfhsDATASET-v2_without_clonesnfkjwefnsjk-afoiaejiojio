//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct song_node {
    char title[50];
    char artist[50];
    struct song_node *next;
} song_node;

song_node *head = NULL;

void add_song(char *title, char *artist) {
    song_node *new_song = malloc(sizeof(song_node));
    strcpy(new_song->title, title);
    strcpy(new_song->artist, artist);
    new_song->next = head;
    head = new_song;
}

void print_songs() {
    song_node *current = head;
    while (current != NULL) {
        printf("%s by %s\n", current->title, current->artist);
        current = current->next;
    }
}

void search_songs(char *query) {
    song_node *current = head;
    while (current != NULL) {
        if (strstr(current->title, query) != NULL || strstr(current->artist, query) != NULL) {
            printf("%s by %s\n", current->title, current->artist);
        }
        current = current->next;
    }
}

int main() {
    add_song("Bohemian Rhapsody", "Queen");
    add_song("Stairway to Heaven", "Led Zeppelin");
    add_song("Hotel California", "Eagles");
    add_song("Imagine", "John Lennon");
    add_song("Yesterday", "The Beatles");

    printf("Welcome to the Music Library!\n");
    printf("-----------------------------\n");

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add a song\n");
        printf("2. Print all songs\n");
        printf("3. Search for a song\n");
        printf("4. Quit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char title[50], artist[50];
                printf("Enter the song title: ");
                scanf("%s", title);
                printf("Enter the artist: ");
                scanf("%s", artist);
                add_song(title, artist);
                printf("Song added successfully!\n");
                break;
            case 2:
                printf("Here's a list of all the songs:\n");
                print_songs();
                break;
            case 3:
                char query[50];
                printf("Enter the song title or artist you want to search for: ");
                scanf("%s", query);
                printf("Here are the results:\n");
                search_songs(query);
                break;
            case 4:
                printf("Goodbye! Come back soon!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}