//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define WIDTH 50
#define HEIGHT 10
#define FONT_SIZE 3

typedef struct {
    char symbol;
    int x;
    int y;
} Character;

Character char_set[10] = {
    {'O', 1, 1}, {'X', 2, 1}, {'I', 3, 1}, {'S', 4, 1}, {'Z', 5, 1},
    {'L', 1, 2}, {'T', 2, 2}, {'E', 3, 2}, {'N', 4, 2}, {'M', 5, 2}
};

void print_char(Character c) {
    for (int i = 0; i < FONT_SIZE; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i >= c.y && i < c.y + FONT_SIZE &&
                j >= c.x && j < c.x + WIDTH) {
                putchar(c.symbol);
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

void print_string(char* str) {
    Character* current = char_set;
    int length = strlen(str);

    for (int i = 0; i < length; i++) {
        if (str[i] == ' ') {
            putchar(' ');
            continue;
        }

        for (int j = 0; j < 10; j++) {
            if (str[i] == current->symbol) {
                print_char(current[j]);
                break;
            }
            current++;
        }
    }

    putchar('\n');
}

int main() {
    int fd;
    char* filename = "example.txt";

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    ssize_t nread;

    while ((nread = read(fd, buffer, sizeof(buffer))) > 0) {
        char* token = strtok(buffer, " ");
        while (token != NULL) {
            print_string(token);
            token = strtok(NULL, " ");
        }
    }

    close(fd);

    return EXIT_SUCCESS;
}