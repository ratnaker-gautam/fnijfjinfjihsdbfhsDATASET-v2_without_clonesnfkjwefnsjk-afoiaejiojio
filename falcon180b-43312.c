//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_ENTRIES 1000
#define ENTRY_SIZE 1024
#define FILENAME "diary.txt"

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry;

void write_entry(diary_entry *entry) {
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        printf("Error: could not open file %s.\n", FILENAME);
        exit(1);
    }
    fprintf(file, "%s - %s\n", entry->date, entry->entry);
    fclose(file);
}

void read_entries(diary_entry entries[]) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Error: could not open file %s.\n", FILENAME);
        exit(1);
    }
    int num_entries = 0;
    while (fgets(entries[num_entries].date, sizeof(entries[num_entries].date), file)!= NULL) {
        fgets(entries[num_entries].entry, ENTRY_SIZE, file);
        num_entries++;
        if (num_entries >= MAX_ENTRIES) {
            break;
        }
    }
    fclose(file);
}

void generate_date(char *date) {
    time_t now = time(NULL);
    strftime(date, sizeof(date), "%Y-%m-%d", localtime(&now));
}

void prompt_entry() {
    char entry[ENTRY_SIZE];
    printf("Enter your entry:\n");
    fgets(entry, ENTRY_SIZE, stdin);
    entry[strcspn(entry, "\n")] = '\0';
}

int main() {
    diary_entry entries[MAX_ENTRIES];
    int num_entries = 0;
    char date[20];
    generate_date(date);
    read_entries(entries);
    printf("Welcome to your digital diary!\n");
    while (true) {
        printf("\n%s\n", date);
        for (int i = 0; i < num_entries; i++) {
            printf("%s\n", entries[i].date);
            printf("%s\n", entries[i].entry);
        }
        printf("\n");
        prompt_entry();
        write_entry(&entries[num_entries]);
        num_entries++;
        if (num_entries >= MAX_ENTRIES) {
            printf("Error: diary is full. Please delete some entries.\n");
            break;
        }
    }
    return 0;
}