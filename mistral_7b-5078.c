//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define ART_WIDTH 40
#define ART_HEIGHT 10

char art[ART_HEIGHT][ART_WIDTH];

void draw_line(int x, int y, char c) {
    for (int i = 0; i < ART_WIDTH; i++) {
        art[y][i] = (i == x) ? c : art[y][i];
    }
}

void init_art() {
    for (int y = 0; y < ART_HEIGHT; y++) {
        for (int x = 0; x < ART_WIDTH; x++) {
            art[y][x] = ' ';
        }
    }

    draw_line(0, 0, '#');
    draw_line(ART_WIDTH - 1, 0, '#');

    for (int y = 1; y < ART_HEIGHT - 1; y++) {
        draw_line(0, y, ' ');
        draw_line(ART_WIDTH - 1, y, ' ');
        draw_line(ART_WIDTH / 2, y, '*');
    }

    draw_line(0, ART_HEIGHT - 1, '#');
    draw_line(ART_WIDTH - 1, ART_HEIGHT - 1, '#');
}

void save_art_to_file(const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    for (int y = 0; y < ART_HEIGHT; y++) {
        for (int x = 0; x < ART_WIDTH; x++) {
            write(fd, &art[y][x], 1);
        }
        write(fd, "\n", 1);
    }

    close(fd);
}

int main() {
    init_art();

    save_art_to_file("mystery.asc");

    printf("The enigmatic ASCII art has been saved to \"mystery.asc\".\n");

    return 0;
}

// The cryptic program creates an ASCII art of an inverted pyramid with a
// single asterisk at its tip. The art is then saved to a file named "mystery.asc".