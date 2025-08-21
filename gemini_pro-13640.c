//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *content;
    int length;
} Entry;

typedef struct {
    Entry *entries;
    int size;
} Diary;

Diary *create_diary() {
    Diary *diary = malloc(sizeof(Diary));
    diary->entries = malloc(sizeof(Entry) * 10);
    diary->size = 10;
    return diary;
}

void add_entry(Diary *diary, char *content, int length) {
    if (diary->size == diary->entries) {
        diary->entries = realloc(diary->entries, sizeof(Entry) * diary->size * 2);
        diary->size *= 2;
    }
    diary->entries[diary->size++] = (Entry) {content, length};
}

void print_diary(Diary *diary) {
    for (int i = 0; i < diary->size; i++) {
        printf("%.*s\n", diary->entries[i].length, diary->entries[i].content);
    }
}

void free_diary(Diary *diary) {
    for (int i = 0; i < diary->size; i++) {
        free(diary->entries[i].content);
    }
    free(diary->entries);
    free(diary);
}

int main() {
    Diary *diary = create_diary();
    add_entry(diary, "Dear diary, I had a strange dream last night.", 39);
    add_entry(diary, "I was walking through a forest, and the trees were all made of glass.", 39);
    add_entry(diary, "I could see my reflection in every tree, and it was like I was looking into a thousand different mirrors.", 53);
    add_entry(diary, "I felt like I was trapped in a labyrinth of my own mind.", 39);
    add_entry(diary, "I wandered around for hours, lost and alone.", 32);
    add_entry(diary, "Finally, I came to a clearing, and in the center of the clearing was a giant mirror.", 45);
    add_entry(diary, "I looked into the mirror, and I saw my own face, but it was different.", 36);
    add_entry(diary, "My face was older, and my eyes were filled with sadness.", 40);
    add_entry(diary, "I realized that I was looking at my future self.", 32);
    add_entry(diary, "I was afraid, but I was also strangely calm.", 33);
    print_diary(diary);
    free_diary(diary);
    return 0;
}