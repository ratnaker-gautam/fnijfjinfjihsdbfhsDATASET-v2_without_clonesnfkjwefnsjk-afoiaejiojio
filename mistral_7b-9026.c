//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define PUZZLE_PIECE_SIZE 32
#define NUM_PUZZLE_PIECES 1024
#define PUZZLE_IMAGE_WIDTH 8
#define PUZZLE_IMAGE_HEIGHT 8

typedef struct {
    unsigned char data[PUZZLE_PIECE_SIZE];
    unsigned int x, y;
} PuzzlePiece;

void generate_puzzle(PuzzlePiece puzzle[NUM_PUZZLE_PIECES]) {
    unsigned int i, j, k;
    for (i = 0; i < NUM_PUZZLE_PIECES; ++i) {
        puzzle[i].x = i % (PUZZLE_IMAGE_WIDTH * PUZZLE_IMAGE_HEIGHT);
        puzzle[i].y = i / (PUZZLE_IMAGE_WIDTH * PUZZLE_IMAGE_HEIGHT);
        for (j = 0; j < PUZZLE_PIECE_SIZE; ++j) {
            puzzle[i].data[j] = (i % 2) ? 0xFF : 0x00;
            for (k = 0; k < 8; ++k) {
                int dx = j % 8 - 4 < 0 ? 8 + (j % 8 - 4) : j % 8 - 4;
                int dy = j / 8 - 4 < 0 ? 8 + (j / 8 - 4) : j / 8 - 4;
                if (puzzle[i].x + dx >= 0 && puzzle[i].x + dx < PUZZLE_IMAGE_WIDTH &&
                    puzzle[i].y + dy >= 0 && puzzle[i].y + dy < PUZZLE_IMAGE_HEIGHT) {
                    int neighbor_index = puzzle[i].y * PUZZLE_IMAGE_WIDTH * PUZZLE_IMAGE_HEIGHT +
                                         puzzle[i].x + dx + puzzle[i].y * PUZZLE_IMAGE_WIDTH + dy;
                    puzzle[i].data[j] ^= puzzle[neighbor_index].data[j];
                }
            }
        }
    }
}

void save_puzzle_to_file(const char *filename, const PuzzlePiece puzzle[NUM_PUZZLE_PIECES]) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    size_t puzzle_size = NUM_PUZZLE_PIECES * PUZZLE_PIECE_SIZE;
    if (write(fd, puzzle, puzzle_size) != puzzle_size) {
        perror("write");
        exit(EXIT_FAILURE);
    }
    close(fd);
}

int main() {
    PuzzlePiece puzzle[NUM_PUZZLE_PIECES];
    generate_puzzle(puzzle);
    save_puzzle_to_file("puzzle.bin", puzzle);
    printf("Puzzle generated and saved to puzzle.bin\n");
    return EXIT_SUCCESS;
}