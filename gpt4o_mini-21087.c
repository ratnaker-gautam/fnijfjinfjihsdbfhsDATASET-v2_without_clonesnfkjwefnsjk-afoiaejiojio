//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARTICLES 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int year;
} Article;

typedef struct {
    Article articles[MAX_ARTICLES];
    int count;
} Database;

void initDatabase(Database *db) {
    db->count = 0;
}

void addArticle(Database *db, const char *title, const char *author, int year) {
    if (db->count < MAX_ARTICLES) {
        strncpy(db->articles[db->count].title, title, TITLE_LENGTH);
        strncpy(db->articles[db->count].author, author, AUTHOR_LENGTH);
        db->articles[db->count].year = year;
        db->count++;
    } else {
        printf("Database is full. Cannot add more articles.\n");
    }
}

int searchByTitle(Database *db, const char *title) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->articles[i].title, title) == 0) {
            return i; // Return index of the found article
        }
    }
    return -1; // Article not found
}

void displayArticle(const Article *article) {
    printf("Title: %s\n", article->title);
    printf("Author: %s\n", article->author);
    printf("Year: %d\n\n", article->year);
}

void displayDatabase(const Database *db) {
    if (db->count == 0) {
        printf("Database is empty.\n");
        return;
    }
    for (int i = 0; i < db->count; i++) {
        displayArticle(&db->articles[i]);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    addArticle(&db, "Deep Learning for Computer Vision", "John Doe", 2023);
    addArticle(&db, "An Introduction to Quantum Computing", "Jane Smith", 2021);
    addArticle(&db, "Advances in Artificial Intelligence", "Alice Brown", 2020);
    
    printf("Current Database:\n");
    displayDatabase(&db);

    char searchTitle[TITLE_LENGTH];
    printf("Enter the title of the article you want to search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline character

    int index = searchByTitle(&db, searchTitle);
    if (index != -1) {
        printf("Article found:\n");
        displayArticle(&db.articles[index]);
    } else {
        printf("Article not found.\n");
    }

    return 0;
}