//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_LENGTH 1024

typedef struct {
    char date[20];
    char entry[GRATITUDE_LENGTH];
} gratitude_entry_t;

typedef struct {
    gratitude_entry_t entries[10];
    int current_index;
} gratitude_list_t;

gratitude_list_t* create_gratitude_list() {
    gratitude_list_t* list = (gratitude_list_t*) malloc(sizeof(gratitude_list_t));
    list->current_index = 0;
    return list;
}

void add_gratitude(gratitude_list_t* list, const char* date, const char* entry) {
    gratitude_entry_t* new_entry = (gratitude_entry_t*) malloc(sizeof(gratitude_entry_t));
    strcpy(new_entry->date, date);
    strcpy(new_entry->entry, entry);
    list->entries[list->current_index] = *new_entry;
    list->current_index++;
}

void display_gratitude(gratitude_list_t* list) {
    for (int i = 0; i < list->current_index; i++) {
        printf("%s: %s\n", list->entries[i].date, list->entries[i].entry);
    }
}

int main() {
    gratitude_list_t* list = create_gratitude_list();

    // Add some gratitude entries
    add_gratitude(list, "January 1st", "Woke up to a beautiful sunrise");
    add_gratitude(list, "January 2nd", "Had a delicious breakfast made by my loving partner");
    add_gratitude(list, "January 3rd", "Found a penny on the ground, what a lucky day!");

    // Display the gratitude list
    display_gratitude(list);

    // Free the memory
    free(list);

    return 0;
}