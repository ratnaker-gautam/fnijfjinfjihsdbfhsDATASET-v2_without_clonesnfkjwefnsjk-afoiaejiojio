//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define SIZE 100

void print_ascii_art(void);
void print_file_content(const char *filename);
void print_random_string(void);

int main() {
    int ch;
    print_ascii_art();
    print_file_content("ascii_art.txt");
    print_random_string();
    return 0;
}

void print_ascii_art(void) {
    printf("\n*************************************************\n");
    printf("*                                               *\n");
    printf("*                                               *\n");
    printf("*          _______   _______  _______          *\n");
    printf("*         /       \\ /          \\/          \\ *\n");
    printf("*        |   (-----<|  (_)------<|  (_)------<| *\n");
    printf("*        |   \\     \\|   \\      \\|   \\      \\ \\ *\n");
    printf("*        |    \\____|    \\_____|    \\_____|  \\|*\n");
    printf("*        |________|________|________|________|\n");
    printf("*                                               *\n");
    printf("*************************************************\n");
}

void print_file_content(const char *filename) {
    int fd;
    char buffer[SIZE];
    ssize_t bytes_read;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    while ((bytes_read = read(fd, buffer, SIZE)) > 0) {
        printf("%s", buffer);
    }

    close(fd);
}

void print_random_string(void) {
    char *strings[] = {"Hello, World!\n", "The quick brown fox jumps over the lazy dog.\n", "Coding is fun!\n"};
    int random_index = rand() % (sizeof(strings) / sizeof(strings[0]));

    printf("%s", strings[random_index]);
}