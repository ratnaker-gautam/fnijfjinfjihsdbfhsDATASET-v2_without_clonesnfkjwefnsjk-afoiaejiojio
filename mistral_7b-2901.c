//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void print_romeo_line(char *line) {
    printf("\033[1;31m"); // Set color to red
    printf("%s\n", line);
    printf("\033[0m"); // Reset color
}

void print_juliet_line(char *line) {
    printf("\033[1;35m"); // Set color to pink
    printf("%s\n", line);
    printf("\033[0m"); // Reset color
}

void print_star() {
    printf("*");
    fflush(stdout);
    usleep(50000); // Sleep for 50ms
}

void print_line() {
    for (int i = 0; i < 50; i++) {
        print_star();
    }
    printf("\n");
}

int main() {
    char *romeo_lines[] = {
        "From fairest creatures we desire increase,",
        "That thereby beauty's rose might never die,",
        "But as the riper should by time decease,",
        "His tender heir might bear his memory:",
        "But thou contracted to a closer scope",
        "In tender Holiness, where none shall see,",
        "Save thy most loving."
    };

    char *juliet_lines[] = {
        "That I may live, and hence leave thee to live,",
        "Or lie in cold obstruction, hanged like an appall'd ghost,",
        "Or some conceiv'd pang-tormented shot,",
        "That I must bear it, cannot choose but feel it,",
        "Or by a batter'd peak, or bruis'd, or gashed,",
        "Or helplesly enslave'd, strike me dead rather!",
        "O speak again, bright angel! for thou art,",
        "As glorious to this night, being o'er my head,",
        "As a winged messenger of peace,",
        "Home hath my banish'd lady."
    };

    for (int i = 0; i < 7; i++) {
        print_line();
        if (i % 2 == 0) {
            print_romeo_line(romeo_lines[i / 2]);
        } else {
            print_juliet_line(juliet_lines[i / 2]);
        }
    }

    return 0;
}