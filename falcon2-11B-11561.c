//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_SHEETS 100
#define MAX_TITLES 100
#define MAX_ARTISTS 100

struct sheet {
    char name[MAX_LENGTH];
    char artist[MAX_LENGTH];
    int num_titles;
    int *titles;
};

struct sheet sheets[MAX_SHEETS];

void create_sheet(struct sheet *sheet, char name[], char artist[]) {
    strncpy(sheet->name, name, MAX_LENGTH);
    strncpy(sheet->artist, artist, MAX_LENGTH);
    sheet->num_titles = 0;
    sheet->titles = NULL;
}

void delete_sheet(struct sheet *sheet) {
    free(sheet->titles);
}

void add_title(struct sheet *sheet, int title) {
    if (sheet->num_titles >= MAX_TITLES) {
        printf("Sheet '%s' is full.\n", sheet->name);
        return;
    }
    sheet->titles[sheet->num_titles] = title;
    sheet->num_titles++;
}

void print_sheet(struct sheet *sheet) {
    printf("Sheet '%s' by %s:\n", sheet->name, sheet->artist);
    printf("- ");
    for (int i = 0; i < sheet->num_titles; i++) {
        printf("%d ", sheet->titles[i]);
    }
    printf("\n");
}

int main() {
    struct sheet sheet1;
    create_sheet(&sheet1, "Symphony No. 9", "Ludwig van Beethoven");
    add_title(&sheet1, 1);
    add_title(&sheet1, 2);
    add_title(&sheet1, 3);
    print_sheet(&sheet1);

    struct sheet sheet2;
    create_sheet(&sheet2, "Symphony No. 5", "Pyotr Ilyich Tchaikovsky");
    add_title(&sheet2, 1);
    add_title(&sheet2, 2);
    print_sheet(&sheet2);

    return 0;
}