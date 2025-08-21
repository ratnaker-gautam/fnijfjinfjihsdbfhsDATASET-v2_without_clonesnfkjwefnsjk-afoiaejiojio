//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define DATABASE_FILE "database.db"
#define RECORD_SIZE 1024

struct record {
    char name[20];
    char address[40];
    int age;
};

void create_database(void) {
    int fd;
    char buffer[RECORD_SIZE];
    struct record record;

    fd = open(DATABASE_FILE, O_CREAT | O_TRUNC | O_WRONLY, 0666);
    if (fd == -1) {
        perror("Error creating database");
        exit(1);
    }

    for (int i = 0; i < 10; i++) {
        record.name[0] = 'A' + i;
        record.address[0] = '1234' + i;
        record.age = i * 2;

        snprintf(buffer, RECORD_SIZE, "%s %s %d", record.name, record.address, record.age);
        write(fd, buffer, strlen(buffer));
    }

    close(fd);
}

int find_record(char *name) {
    int fd;
    char buffer[RECORD_SIZE];
    struct record record;
    off_t offset;

    fd = open(DATABASE_FILE, O_RDONLY, 0666);
    if (fd == -1) {
        perror("Error opening database");
        exit(1);
    }

    offset = lseek(fd, 0, SEEK_END);
    if (offset == -1) {
        perror("Error seeking to end of database");
        exit(1);
    }

    read(fd, buffer, RECORD_SIZE);
    while (strstr(buffer, name)) {
        record.name[0] = 'A' + strcspn(buffer, name);
        record.address[0] = '1234' + strcspn(buffer, name);
        record.age = atoi(strstr(buffer, name) + 1);

        printf("Found record: %s %s %d\n", record.name, record.address, record.age);
    }

    close(fd);
    return 0;
}

int main(void) {
    create_database();
    find_record("Alice");
    return 0;
}