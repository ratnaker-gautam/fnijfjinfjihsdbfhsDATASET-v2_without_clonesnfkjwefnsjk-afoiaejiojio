//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

struct entry {
    time_t timestamp;
    char *text;
};

struct diary {
    struct entry *entries;
    int num_entries;
};

struct diary *create_diary() {
    struct diary *diary = malloc(sizeof(struct diary));
    diary->entries = malloc(sizeof(struct entry));
    diary->num_entries = 0;

    return diary;
}

void add_entry(struct diary *diary, char *text) {
    diary->entries = realloc(diary->entries, sizeof(struct entry) * (diary->num_entries + 1));
    diary->entries[diary->num_entries].timestamp = time(NULL);
    diary->entries[diary->num_entries].text = malloc(strlen(text) + 1);
    strcpy(diary->entries[diary->num_entries].text, text);
    diary->num_entries++;
}

void read_entry(struct diary *diary, int index) {
    if (index < 0 || index >= diary->num_entries) {
        printf("Invalid entry index\n");
        return;
    }

    struct entry *entry = &diary->entries[index];
    printf("Entry %d (%s):\n%s\n", index + 1, ctime(&entry->timestamp), entry->text);
}

void delete_entry(struct diary *diary, int index) {
    if (index < 0 || index >= diary->num_entries) {
        printf("Invalid entry index\n");
        return;
    }

    free(diary->entries[index].text);
    for (int i = index; i < diary->num_entries - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->num_entries--;
    diary->entries = realloc(diary->entries, sizeof(struct entry) * diary->num_entries);
}

void save_diary(struct diary *diary, char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Could not open file '%s' for writing\n", filename);
        return;
    }

    for (int i = 0; i < diary->num_entries; i++) {
        struct entry *entry = &diary->entries[i];
        fprintf(fp, "%ld %s\n", entry->timestamp, entry->text);
    }

    fclose(fp);
}

void load_diary(struct diary *diary, char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Could not open file '%s' for reading\n", filename);
        return;
    }

    while (!feof(fp)) {
        long timestamp;
        char *text;
        fscanf(fp, "%ld %[^\n]s\n", &timestamp, &text);

        add_entry(diary, text);
        free(text);
    }

    fclose(fp);
}

int main() {
    struct diary *diary = create_diary();

    int choice;
    do {
        printf("1. Add entry\n");
        printf("2. Read entry\n");
        printf("3. Delete entry\n");
        printf("4. Save diary\n");
        printf("5. Load diary\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char *text = malloc(1024);
                printf("Enter text: ");
                scanf(" %[^\n]s", text);
                add_entry(diary, text);
                free(text);
                break;
            case 2:
                int index;
                printf("Enter index: ");
                scanf("%d", &index);
                read_entry(diary, index);
                break;
            case 3:
                printf("Enter index: ");
                scanf("%d", &index);
                delete_entry(diary, index);
                break;
            case 4:
                char *filename;
                printf("Enter filename: ");
                scanf("%s", filename);
                save_diary(diary, filename);
                free(filename);
                break;
            case 5:
                printf("Enter filename: ");
                scanf("%s", filename);
                load_diary(diary, filename);
                free(filename);
                break;
            case 6:
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 6);

    for (int i = 0; i < diary->num_entries; i++) {
        free(diary->entries[i].text);
    }
    free(diary->entries);
    free(diary);

    return 0;
}