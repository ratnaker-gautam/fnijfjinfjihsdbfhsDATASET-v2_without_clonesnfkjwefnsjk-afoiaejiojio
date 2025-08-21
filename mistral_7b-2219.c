//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256

typedef struct Note {
    char name;
    int duration;
    struct Note *next;
} Note;

typedef struct Song {
    char title[MAX_LINE];
    int tempo;
    Note *notes;
    int num_notes;
    struct Song *next;
} Song;

void print_error(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(EXIT_FAILURE);
}

Note *create_note(char name, int duration) {
    Note *note = (Note *) malloc(sizeof(Note));
    if (!note) print_error("Failed to allocate memory for note.\n");
    note->name = name;
    note->duration = duration;
    note->next = NULL;
    return note;
}

Song *create_song(const char *title, int tempo) {
    Song *song = (Song *) malloc(sizeof(Song));
    if (!song) print_error("Failed to allocate memory for song.\n");
    strncpy(song->title, title, MAX_LINE);
    song->tempo = tempo;
    song->num_notes = 0;
    song->notes = NULL;
    song->next = NULL;
    return song;
}

void add_note_to_song(Song *song, Note *note) {
    if (!song) print_error("Invalid song pointer.\n");
    if (!note) print_error("Invalid note pointer.\n");

    note->next = song->notes;
    song->notes = note;
    song->num_notes++;
}

void print_song(const Song *song) {
    Note *note = song->notes;
    printf("%s - Tempo: %d\n", song->title, song->tempo);
    while (note) {
        printf("%c (%d) ", note->name, note->duration);
        note = note->next;
    }
    printf("\n");
}

void free_song(Song *song) {
    Note *current_note, *next_note;
    while (song) {
        next_note = song->next;
        free(song);
        song = next_note;
    }

    current_note = song->notes;
    while (current_note) {
        next_note = current_note->next;
        free(current_note);
        current_note = next_note;
    }
}

int main() {
    Song *happy_birthday = create_song("Happy Birthday", 120);
    Note *notes[5];

    notes[0] = create_note('C', 4);
    notes[1] = create_note('D', 4);
    notes[2] = create_note('E', 4);
    notes[3] = create_note('F', 4);
    notes[4] = create_note('G', 4);

    add_note_to_song(happy_birthday, notes[0]);
    add_note_to_song(happy_birthday, notes[1]);
    add_note_to_song(happy_birthday, notes[2]);
    add_note_to_song(happy_birthday, notes[3]);
    add_note_to_song(happy_birthday, notes[4]);

    print_song(happy_birthday);
    free_song(happy_birthday);

    return 0;
}