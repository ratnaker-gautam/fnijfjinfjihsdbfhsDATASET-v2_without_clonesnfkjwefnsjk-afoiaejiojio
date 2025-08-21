//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LEN 256

typedef struct {
    char name[FILENAME_LEN];
    int isRecovered;
} File;

typedef struct {
    File files[MAX_FILES];
    int count;
} Recovery;

void introduce(Recovery *r) {
    printf("In fair Verona, where we lay our scene,\n");
    printf("A tale of lost data, in digital dreams.\n");
}

void declare_love(File *file) {
    if (file->isRecovered) {
        printf("%s has returned, a relic of love found again!\n", file->name);
    } else {
        printf("%s, alas, remains unclaimed, a whisper of loss forever.\n", file->name);
    }
}

void recover_data(Recovery *r) {
    for (int i = 0; i < r->count; i++) {
        if (!r->files[i].isRecovered) {
            // Simulating recovery
            printf("O, gentle file %s, I summon thee to arise from thine ashes!\n", r->files[i].name);
            r->files[i].isRecovered = 1;
            declare_love(&r->files[i]);
        }
    }
}

void create_file(Recovery *r, const char *name) {
    if (r->count < MAX_FILES) {
        strncpy(r->files[r->count].name, name, FILENAME_LEN);
        r->files[r->count].isRecovered = 0; // File not recovered
        r->count++;
    } else {
        printf("Alas! Too many files for this tale to hold.\n");
    }
}

void display_files(const Recovery *r) {
    printf("These files lie in wait, like star-crossed lovers:\n");
    for (int i = 0; i < r->count; i++) {
        printf("File: %s, Status: %s\n", r->files[i].name,
               r->files[i].isRecovered ? "Recovered" : "Lost");
    }
}

int main() {
    Recovery recovery_db;
    recovery_db.count = 0;

    introduce(&recovery_db);
    
    create_file(&recovery_db, "Romeo.docx");
    create_file(&recovery_db, "Juliet.txt");
    create_file(&recovery_db, "Verona.pptx");

    display_files(&recovery_db);

    printf("\nThe recovery shall commence...\n");
    recover_data(&recovery_db);
    
    printf("\nAlas! The story unfolds:\n");
    display_files(&recovery_db);

    printf("\nAnd thus, with heart and code entwined,\n");
    printf("The lost became found, in data’s embrace, we combined.\n");

    return 0;
}