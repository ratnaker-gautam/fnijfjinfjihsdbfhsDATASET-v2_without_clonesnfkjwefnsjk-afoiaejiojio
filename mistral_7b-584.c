//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <stdbool.h>

#define MAX_STRING_LENGTH 1024
#define NUM_STRINGS 100
#define FILE_NAME "typing_test.txt"

struct string_data {
    char *str;
    size_t length;
};

struct string_data *strings;
void read_file_to_strings(void);
bool file_exists(const char *filename);

int main(void) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    read_file_to_strings();

    for (size_t i = 0; i < NUM_STRINGS; i++) {
        printf("Type the following string: %s\n", strings[i].str);
        fflush(stdout);

        char user_input[MAX_STRING_LENGTH];
        memset(user_input, 0, MAX_STRING_LENGTH);
        scanf("%[^\n]", user_input);
        getchar();

        if (strcmp(strings[i].str, user_input) != 0) {
            printf("Incorrect! The correct answer was: %s\n", strings[i].str);
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000.0;
    printf("Total time elapsed: %.2f seconds\n", elapsed_time);

    for (size_t i = 0; i < NUM_STRINGS; i++) {
        free(strings[i].str);
    }
    free(strings);

    return 0;
}

void read_file_to_strings(void) {
    if (!file_exists(FILE_NAME)) {
        printf("Error: File %s not found.\n", FILE_NAME);
        exit(EXIT_FAILURE);
    }

    int fd = open(FILE_NAME, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    struct stat st;
    if (fstat(fd, &st) < 0) {
        perror("Error getting file stats");
        exit(EXIT_FAILURE);
    }

    strings = malloc(NUM_STRINGS * sizeof(struct string_data));
    if (!strings) {
        perror("Error allocating memory for strings");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_STRING_LENGTH];
    size_t total_length = 0;

    for (size_t i = 0; i < NUM_STRINGS; i++) {
        size_t current_length = read(fd, buffer, MAX_STRING_LENGTH);
        if (current_length <= 0) {
            if (feof(fd)) {
                break;
            } else {
                perror("Error reading from file");
                exit(EXIT_FAILURE);
            }
        }

        strings[i].str = malloc(current_length + 1);
        if (!strings[i].str) {
            perror("Error allocating memory for string");
            exit(EXIT_FAILURE);
        }

        strncpy(strings[i].str, buffer, current_length + 1);
        strings[i].length = current_length;

        total_length += current_length + 1;
    }

    close(fd);

    char extra_buffer[MAX_STRING_LENGTH];
    memset(extra_buffer, 0, MAX_STRING_LENGTH);
    char *extra_string = realloc(strings, (NUM_STRINGS + 1) * sizeof(struct string_data));
    if (!extra_string) {
        perror("Error allocating memory for extra string");
        exit(EXIT_FAILURE);
    }

    strings[NUM_STRINGS].str = extra_buffer;
    strings[NUM_STRINGS].length = 0;
}

bool file_exists(const char *filename) {
    struct stat st;
    return stat(filename, &st) == 0;
}