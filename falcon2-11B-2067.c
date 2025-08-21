//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

int addSong(const char *songName, const char *artist) {
    FILE *fp;
    fp = fopen("songs.txt", "a");
    fprintf(fp, "%s - %s\n", songName, artist);
    fclose(fp);
    return 0;
}

int deleteSong(const char *songName) {
    FILE *fp;
    fp = fopen("songs.txt", "r");
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, fp))!= -1) {
        if (strcmp(line, songName) == 0) {
            free(line);
            unlink("songs.txt");
            return 0;
        }
    }

    free(line);
    fclose(fp);
    return 1;
}

char *searchSong(const char *songName) {
    FILE *fp;
    fp = fopen("songs.txt", "r");
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, fp))!= -1) {
        if (strcmp(line, songName) == 0) {
            free(line);
            return line;
        }
    }

    free(line);
    fclose(fp);
    return NULL;
}

int main() {
    char choice;
    while ((choice = getchar())!= EOF) {
        switch (choice) {
            case 'a':
                addSong("songName", "artistName");
                break;
            case 'd':
                deleteSong("songName");
                break;
            case's':
                char *song = searchSong("songName");
                if (song) {
                    printf("%s\n", song);
                    free(song);
                }
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}