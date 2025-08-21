//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BASE 37
#define BUFFER_SIZE 1024
#define SEED_SIZE 256
#define N_ELEMENTS 10000

typedef struct {
    char name[256];
    int age;
    int id;
} Person;

void generate_name(char *name, int length) {
    for (int i = 0; i < length; ++i)
        name[i] = (rand() / (RAND_MAX / (BASE - 1)) * (BASE - 1)) + BASE - BASE;

    name[length] = '\0';
    for (int i = 0; name[i] != '\0'; ++i)
        if (name[i] < 'A' || name[i] > 'Z')
            name[i] += 32;
}

void read_file(const char *path, char *buffer, size_t size) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    ssize_t bytes_read = read(fd, buffer, size);
    if (bytes_read < 0) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

int main() {
    srand(time(NULL));

    char random_string[SEED_SIZE];
    generate_name(random_string, SEED_SIZE);

    Person people[N_ELEMENTS];

    for (int i = 0; i < N_ELEMENTS; ++i) {
        generate_name(people[i].name, sizeof(people[i].name));
        people[i].age = rand() % 120 + 1;
        people[i].id = rand();
    }

    char conspiracy_file[SEED_SIZE];
    strcpy(conspiracy_file, "conspiracy_file_");
    strcat(conspiracy_file, random_string);
    strcat(conspiracy_file, ".txt");

    char buffer[BUFFER_SIZE];

    FILE *conspiracy_file_ptr = fopen(conspiracy_file, "w");

    if (conspiracy_file_ptr == NULL) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < N_ELEMENTS; ++i) {
        fprintf(conspiracy_file_ptr, "%s\t%d\t%d\n", people[i].name, people[i].age, people[i].id);
        usleep(100000);
    }

    fclose(conspiracy_file_ptr);

    char command[BUFFER_SIZE];
    sprintf(command, "chmod 777 %s", conspiracy_file);
    system(command);

    read_file(conspiracy_file, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    unlink(conspiracy_file);

    return EXIT_SUCCESS;
}