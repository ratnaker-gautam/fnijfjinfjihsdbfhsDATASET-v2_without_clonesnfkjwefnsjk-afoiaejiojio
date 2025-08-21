//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLAUSE_LENGTH 256
#define MAX_CLAUSE_COUNT 10

typedef struct {
    char clues[MAX_CLAUSE_COUNT][MAX_CLAUSE_LENGTH];
    int clue_count;
} ClueBook;

void init_clue_book(ClueBook* book) {
    book->clue_count = 0;
}

void add_clue(ClueBook* book, const char* clue) {
    if (book->clue_count < MAX_CLAUSE_COUNT) {
        strncpy(book->clues[book->clue_count], clue, MAX_CLAUSE_LENGTH - 1);
        book->clues[book->clue_count][MAX_CLAUSE_LENGTH - 1] = '\0'; // Ensure null termination
        book->clue_count++;
    } else {
        printf("ClueBook is full! Can't add more clues.\n");
    }
}

void print_clues(const ClueBook* book) {
    printf("Clues collected:\n");
    for (int i = 0; i < book->clue_count; i++) {
        printf("%d: %s\n", i + 1, book->clues[i]);
    }
}

void search_keyword(const ClueBook* book, const char* keyword) {
    printf("\nSearching for clues containing '%s':\n", keyword);
    for (int i = 0; i < book->clue_count; i++) {
        if (strstr(book->clues[i], keyword) != NULL) {
            printf("Found: %s\n", book->clues[i]);
        }
    }
}

void combine_clues(const ClueBook* book, char* result) {
    result[0] = '\0'; // Start with an empty string
    for (int i = 0; i < book->clue_count; i++) {
        strcat(result, book->clues[i]);
        strcat(result, " "); // Add space between clues
    }
}

int main() {
    ClueBook book;
    init_clue_book(&book);

    // Adding clues as if discovering them during the investigation
    add_clue(&book, "The butler found a hidden key behind the painting.");
    add_clue(&book, "A mysterious letter was discovered, dated last month.");
    add_clue(&book, "The gardener noted strange footprints near the fountain.");
    add_clue(&book, "A tear in the old carpet revealed a hidden compartment.");
    add_clue(&book, "The letter mentioned a 'midnight rendezvous'.");
    add_clue(&book, "Footprints led towards the old library where secrets lie.");

    // Print all clues collected
    print_clues(&book);

    // Search for a keyword
    search_keyword(&book, "hidden");

    // Combine all clues into a master clue
    char combined_clues[MAX_CLAUSE_LENGTH * MAX_CLAUSE_COUNT];
    combine_clues(&book, combined_clues);
    printf("\nCombined Clues:\n%s\n", combined_clues);

    // Now let's solve the mystery
    printf("Sherlock Holmes begins his analysis...\n");
    
    // Adding a decision-making logic based on clue combinations
    if (strstr(combined_clues, "key") && strstr(combined_clues, "hidden compartment")) {
        printf("Conclusively, it seems the key will unlock the hidden compartment!\n");
    } else {
        printf("The clues remain enigmatic; further investigation is required.\n");
    }
    
    printf("Elementary, dear Watson! The game is truly afoot!\n");
    
    return 0;
}