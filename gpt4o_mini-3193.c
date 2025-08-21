//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 1024

const char* surreal_titles[] = {
    "The Whispering Stars",
    "A Dance of Electric Cacti",
    "Dreams Drifting Through Saffron Skies",
    "The Melody of Forgotten Shadows",
    "Echoes of Invisible Gardens"
};

const char* surreal_authors[] = {
    "G. Fizzlewump",
    "Lysander the Unfathomable",
    "D. A. Dreamweaver",
    "V. M. Cloudfluff",
    "Z. P. Quixote"
};

const char* surreal_subjects[] = {
    "Metaphysical Ramblings",
    "Chimeric Fables",
    "Paradoxical Visions",
    "Whimsical Journeys",
    "Cosmic Reflections"
};

typedef struct {
    char title[MAX_METADATA_LENGTH];
    char author[MAX_METADATA_LENGTH];
    char subject[MAX_METADATA_LENGTH];
    int year;
} SurrealBook;

void randomize_metadata(SurrealBook* book) {
    int title_index = rand() % (sizeof(surreal_titles) / sizeof(surreal_titles[0]));
    int author_index = rand() % (sizeof(surreal_authors) / sizeof(surreal_authors[0]));
    int subject_index = rand() % (sizeof(surreal_subjects) / sizeof(surreal_subjects[0]));

    snprintf(book->title, MAX_METADATA_LENGTH, "%s", surreal_titles[title_index]);
    snprintf(book->author, MAX_METADATA_LENGTH, "%s", surreal_authors[author_index]);
    snprintf(book->subject, MAX_METADATA_LENGTH, "%s", surreal_subjects[subject_index]);
    book->year = 1900 + rand() % 123; // Random year between 1900 and 2022
}

void print_metadata(const SurrealBook* book) {
    printf("Title: \"%s\"\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Subject: %s\n", book->subject);
    printf("Year: %d\n", book->year);
}

void create_surreal_library(int book_count) {
    SurrealBook* library = (SurrealBook*)malloc(book_count * sizeof(SurrealBook));
    if (!library) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    printf("A Surreal Library of %d Dreams:\n\n", book_count);
    
    for (int i = 0; i < book_count; ++i) {
        randomize_metadata(&library[i]);
        print_metadata(&library[i]);
        printf("--------------------------------\n");
    }

    free(library);
}

int main() {
    srand(time(NULL));
    int book_count = 5; // Let’s dream of 5 books
    create_surreal_library(book_count);
    return 0;
}