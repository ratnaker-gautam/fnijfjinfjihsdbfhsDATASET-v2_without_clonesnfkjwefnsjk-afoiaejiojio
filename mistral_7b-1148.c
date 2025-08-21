//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_NAME_LENGTH 100
#define MAX_LINE_LENGTH 255
#define NUM_ELEMENTS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height;
} Person;

int main() {
    Person people[NUM_ELEMENTS];
    char line[MAX_LINE_LENGTH];
    char* token;
    int i;
    int fd;
    struct stat st;

    fd = open("input.txt", O_RDONLY);

    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    while (read(fd, line, MAX_LINE_LENGTH) > 0) {
        token = strtok(line, ",\n");
        strncpy(people[i].name, token, MAX_NAME_LENGTH);
        token = strtok(NULL, ",\n");
        sscanf(token, "%d", &people[i].age);
        token = strtok(NULL, ",\n");
        sscanf(token, "%f", &people[i].height);
        i++;
    }

    close(fd);

    for (i = 0; i < NUM_ELEMENTS; i++) {
        printf("Name: %s, Age: %d, Height: %.2f\n", people[i].name, people[i].age, people[i].height);
    }

    for (i = 0; i < NUM_ELEMENTS; i++) {
        if (strcmp(people[i].name, "John") == 0) {
            printf("Found John! Age: %d, Height: %.2f\n", people[i].age, people[i].height);
            break;
        }
    }

    mkdir("output", 0777);

    fd = open("output/output.txt", O_WRONLY | O_CREAT, 0666);

    for (i = 0; i < NUM_ELEMENTS; i++) {
        fprintf(fd, "Name: %s, Age: %d, Height: %.2f\n", people[i].name, people[i].age, people[i].height);
    }

    close(fd);

    return 0;
}