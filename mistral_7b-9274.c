//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <time.h>

#define BLOCK_SIZE (1024 * 1024)
#define FILENAME "/tmp/performance.dat"

typedef struct {
    int id;
    char name[64];
    float gpa;
} Student;

void read_file(int fd) {
    char buffer[BLOCK_SIZE];
    Student student;
    int i = 0;

    while (read(fd, buffer, BLOCK_SIZE) > 0) {
        memcpy(&student, buffer, sizeof(Student));
        printf("Student %d: %s, GPA: %.2f\n", student.id, student.name, student.gpa);
        i++;
    }

    if (i != 1000000) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

int main() {
    int fd, ret;
    clock_t start, end;

    fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    start = clock();
    read_file(fd);
    end = clock();

    printf("Read %d students from file in %.6f seconds\n", 1000000, (double)(end - start) / CLOCKS_PER_SEC);

    close(fd);
    unlink(FILENAME);

    return EXIT_SUCCESS;
}