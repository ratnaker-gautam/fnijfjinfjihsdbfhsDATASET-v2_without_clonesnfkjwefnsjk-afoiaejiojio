//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct DiaryEntry {
    char *date;
    char *title;
    char *body;
} DiaryEntry;

typedef struct Diary {
    char *filename;
    int num_entries;
    DiaryEntry *entries;
} Diary;

Diary *create_diary(char *filename) {
    Diary *diary = malloc(sizeof(Diary));
    diary->filename = filename;
    diary->num_entries = 0;
    diary->entries = NULL;
    return diary;
}

void add_entry(Diary *diary, char *date, char *title, char *body) {
    diary->entries = realloc(diary->entries, (diary->num_entries + 1) * sizeof(DiaryEntry));
    diary->entries[diary->num_entries].date = malloc(strlen(date) + 1);
    strcpy(diary->entries[diary->num_entries].date, date);
    diary->entries[diary->num_entries].title = malloc(strlen(title) + 1);
    strcpy(diary->entries[diary->num_entries].title, title);
    diary->entries[diary->num_entries].body = malloc(strlen(body) + 1);
    strcpy(diary->entries[diary->num_entries].body, body);
    diary->num_entries++;
}

void save_diary(Diary *diary) {
    FILE *fp = fopen(diary->filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }
    for (int i = 0; i < diary->num_entries; i++) {
        fprintf(fp, "%s\n", diary->entries[i].date);
        fprintf(fp, "%s\n", diary->entries[i].title);
        fprintf(fp, "%s\n", diary->entries[i].body);
    }
    fclose(fp);
}

void load_diary(Diary *diary) {
    FILE *fp = fopen(diary->filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }
    char line[1024];
    while (fgets(line, 1024, fp) != NULL) {
        char *date = strtok(line, "\n");
        char *title = strtok(NULL, "\n");
        char *body = strtok(NULL, "\n");
        add_entry(diary, date, title, body);
    }
    fclose(fp);
}

void print_diary(Diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s\n", diary->entries[i].date);
        printf("%s\n", diary->entries[i].title);
        printf("%s\n", diary->entries[i].body);
        printf("\n");
    }
}

void free_diary(Diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        free(diary->entries[i].date);
        free(diary->entries[i].title);
        free(diary->entries[i].body);
    }
    free(diary->entries);
    free(diary);
}

int main() {
    Diary *diary = create_diary("diary.txt");
    add_entry(diary, "2023-01-01", "New Year's Day", "Had a great time with family and friends.");
    add_entry(diary, "2023-01-02", "Work", "Finished up a big project at work.");
    add_entry(diary, "2023-01-03", "Vacation", "Started a week-long vacation in Hawaii.");
    save_diary(diary);
    load_diary(diary);
    print_diary(diary);
    free_diary(diary);
    return 0;
}