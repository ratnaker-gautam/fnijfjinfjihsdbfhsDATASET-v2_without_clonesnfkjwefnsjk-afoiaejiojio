//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 32
#define MAX_NUMBER 16
#define MAX_ENTRIES 100

struct entry {
    char name[MAX_NAME];
    char number[MAX_NUMBER];
};

struct phonebook {
    struct entry entries[MAX_ENTRIES];
    int num_entries;
};

void add_entry(struct phonebook *pb, char *name, char *number) {
    if (pb->num_entries == MAX_ENTRIES) {
        fprintf(stderr, "Error: phonebook is full\n");
        return;
    }

    strcpy(pb->entries[pb->num_entries].name, name);
    strcpy(pb->entries[pb->num_entries].number, number);
    pb->num_entries++;
}

void print_entry(struct entry *e) {
    printf("%s: %s\n", e->name, e->number);
}

void print_phonebook(struct phonebook *pb) {
    for (int i = 0; i < pb->num_entries; i++) {
        print_entry(&pb->entries[i]);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    struct phonebook pb;
    pb.num_entries = 0;

    char line[MAX_NAME + MAX_NUMBER + 2];
    while (fgets(line, sizeof(line), fp)) {
        char *name = strtok(line, ":");
        char *number = strtok(NULL, "\n");

        if (name != NULL && number != NULL) {
            add_entry(&pb, name, number);
        }
    }

    fclose(fp);

    print_phonebook(&pb);

    return EXIT_SUCCESS;
}