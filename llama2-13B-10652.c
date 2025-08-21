//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 500
#define MAX_ENTRIES 10

typedef struct {
    char *entry_date;
    char *entry_text;
} diary_entry_t;

diary_entry_t diary[MAX_ENTRIES];
int current_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        diary[i].entry_date = malloc(20);
        diary[i].entry_text = malloc(100);
    }
}

void add_entry() {
    char *date = get_date();
    char *text = get_text();
    diary[current_entry].entry_date = date;
    diary[current_entry].entry_text = text;
    current_entry++;
    if (current_entry >= MAX_ENTRIES) {
        current_entry = 0;
    }
}

void display_entries() {
    int i;
    for (i = 0; i < current_entry; i++) {
        printf("%s: %s\n", diary[i].entry_date, diary[i].entry_text);
    }
}

void get_date() {
    char date[20];
    printf("Enter date (mm/dd/yyyy): ");
    fgets(date, 20, stdin);
    return date;
}

void get_text() {
    char text[100];
    printf("Enter text: ");
    fgets(text, 100, stdin);
    return text;
}

int main() {
    init_diary();
    while (1) {
        printf("Welcome to MyDiary!\n");
        printf("Add a new entry: (y/n)? ");
        char choice = getchar();
        if (choice == 'y' || choice == 'Y') {
            add_entry();
        } else if (choice == 'n' || choice == 'N') {
            break;
        }
    }
    display_entries();
    return 0;
}