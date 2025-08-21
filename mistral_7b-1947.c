//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define DIARY_FILE "diary.dat"
#define LINE_SIZE 256
#define NUM_ENTRIES 100

struct entry {
    char title[50];
    char content[LINE_SIZE];
    time_t time;
};

void load() {
    int i, fd;
    struct entry e;

    fd = open(DIARY_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(1);
    }

    for (i = 0; i < NUM_ENTRIES && read(fd, &e, sizeof(e)) > 0; i++) {
        printf("\n%s\n%s\n%s", ctime(&e.time), e.title, e.content);
    }

    close(fd);
}

void save(struct entry *e) {
    int fd;

    fd = open(DIARY_FILE, O_WRONLY | O_APPEND);
    if (fd < 0) {
        perror("Error opening file");
        exit(1);
    }

    write(fd, e, sizeof(*e));
    close(fd);
}

int main() {
    char title[50], content[LINE_SIZE];
    struct entry entry;
    int i;

    printf("Welcome to the C Digital Diary!\n");
    load();

    for (i = 0; i < NUM_ENTRIES; i++) {
        printf("\nEnter title for entry %d: ", i + 1);
        fgets(title, sizeof(title), stdin);
        title[strlen(title) - 1] = '\0'; // remove newline character

        printf("Enter content for entry %d: ", i + 1);
        fgets(content, sizeof(content), stdin);
        content[strlen(content) - 1] = '\0'; // remove newline character

        strcpy(entry.title, title);
        strcpy(entry.content, content);
        entry.time = time(NULL);

        save(&entry);
    }

    printf("\nSaving %d entries...\n", i);

    return 0;
}