//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>

#define MAX_ARRAY_SIZE 100
#define ELEMENT_SIZE sizeof(char)
#define FILENAME "ruins.dat"

struct Ruin {
    char name[20];
    int survival_value;
};

void read_ruins_from_file(struct Ruin ruins[], int *num_ruins);
void print_ruins(struct Ruin ruins[], int num_ruins);
void bubble_sort(struct Ruin ruins[], int num_ruins);

int main() {
    int num_ruins;
    struct Ruin ruins[MAX_ARRAY_SIZE];

    read_ruins_from_file(ruins, &num_ruins);

    printf("\nBefore sorting:\n");
    print_ruins(ruins, num_ruins);

    bubble_sort(ruins, num_ruins);

    printf("\nAfter sorting:\n");
    print_ruins(ruins, num_ruins);

    return 0;
}

void read_ruins_from_file(struct Ruin ruins[], int *num_ruins) {
    int fd = open(FILENAME, O_RDONLY);
    ssize_t num_read;

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while ((num_read = read(fd, ruins, sizeof(struct Ruin))) > 0) {
        if (num_read != sizeof(struct Ruin)) {
            fprintf(stderr, "Invalid data format\n");
            exit(EXIT_FAILURE);
        }
        (*num_ruins)++;
    }

    close(fd);
}

void print_ruins(struct Ruin ruins[], int num_ruins) {
    for (int i = 0; i < num_ruins; i++) {
        printf("%d. %s: %d\n", i+1, ruins[i].name, ruins[i].survival_value);
    }
}

void bubble_sort(struct Ruin ruins[], int num_ruins) {
    for (int i = 0; i < num_ruins-1; i++) {
        for (int j = 0; j < num_ruins-i-1; j++) {
            if (ruins[j].survival_value < ruins[j+1].survival_value) {
                struct Ruin temp = ruins[j];
                ruins[j] = ruins[j+1];
                ruins[j+1] = temp;
            }
        }
    }
}