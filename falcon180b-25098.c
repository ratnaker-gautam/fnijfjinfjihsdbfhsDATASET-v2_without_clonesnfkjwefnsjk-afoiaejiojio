//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int duration;
    int genre;
} MusicFile;

MusicFile music_files[MAX_MUSIC_FILES];
int num_music_files = 0;

void add_music_file(char *file_name, int duration, int genre) {
    if (num_music_files >= MAX_MUSIC_FILES) {
        printf("Error: Can't add more than %d music files.\n", MAX_MUSIC_FILES);
        return;
    }

    strcpy(music_files[num_music_files].file_name, file_name);
    music_files[num_music_files].duration = duration;
    music_files[num_music_files].genre = genre;

    num_music_files++;
}

void list_music_files() {
    printf("Music files:\n");
    for (int i = 0; i < num_music_files; i++) {
        printf("%s (%d seconds, genre %d)\n", music_files[i].file_name, music_files[i].duration, music_files[i].genre);
    }
}

void delete_music_file(char *file_name) {
    for (int i = 0; i < num_music_files; i++) {
        if (strcmp(music_files[i].file_name, file_name) == 0) {
            num_music_files--;
            for (int j = i; j < num_music_files; j++) {
                strcpy(music_files[j].file_name, music_files[j+1].file_name);
                music_files[j].duration = music_files[j+1].duration;
                music_files[j].genre = music_files[j+1].genre;
            }
            break;
        }
    }
}

int main() {
    add_music_file("Beethoven - Symphony No. 9", 67, 1);
    add_music_file("Bach - Brandenburg Concerto No. 3", 12, 2);
    list_music_files();

    delete_music_file("Bach - Brandenburg Concerto No. 3");
    list_music_files();

    return 0;
}