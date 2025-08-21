//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LINE_LENGTH 100
#define FILE_NAME "benchmark.txt"

typedef struct {
    int is_funny;
    char name[50];
    int age;
} Person;

void setup_person(Person *person, const char *name, int age) {
    strcpy(person->name, name);
    person->age = age;
    person->is_funny = rand() % 2;
}

void print_person(const Person *person) {
    printf("Name: %s, Age: %d, Is funny: %s\n", person->name, person->age, person->is_funny ? "Yes" : "No");
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    Person john, jane;
    setup_person(&john, "John Doe", 30);
    setup_person(&jane, "Jane Doe", 25);

    int fd = open(FILE_NAME, O_CREAT | O_WRONLY, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    char funny_line[LINE_LENGTH];
    for (int i = 0; i < 10; i++) {
        snprintf(funny_line, LINE_LENGTH, "%s %d %s is funny? %s!", john.name, john.age, john.is_funny ? "is" : "is not", john.is_funny ? "Hehe" : "Nope");
        write(fd, funny_line, strlen(funny_line) + 1);

        snprintf(funny_line, LINE_LENGTH, "%s %d %s is funny? %s!", jane.name, jane.age, jane.is_funny ? "is" : "is not", jane.is_funny ? "Haha" : "Boo");
        write(fd, funny_line, strlen(funny_line) + 1);

        usleep(100000); // Sleep for 100ms to simulate some work

        if (john.is_funny == jane.is_funny) {
            printf("Warning: John and Jane have the same funny level!\n");
            break;
        }
    }

    close(fd);

    printf("John: "); print_person(&john);
    printf("Jane: "); print_person(&jane);

    return 0;
}