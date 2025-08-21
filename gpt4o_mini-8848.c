//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define SYNTAX_ERROR(length) (length > MAX_RECORDS || length < 0)

typedef struct {
    char name[NAME_LENGTH];
    int street_id;
    time_t last_accessed;
} Citizen;

typedef struct {
    Citizen citizens[MAX_RECORDS];
    int count;
} CyberCityDb;

void initialize_db(CyberCityDb *db) {
    db->count = 0;
}

void add_citizen(CyberCityDb *db, const char *name, int street_id) {
    if (SYNTAX_ERROR(db->count)) {
        fprintf(stderr, "Error: Database full or invalid citizen record!\n");
        return;
    }

    strcpy(db->citizens[db->count].name, name);
    db->citizens[db->count].street_id = street_id;
    db->citizens[db->count].last_accessed = time(NULL);
    db->count++;

    printf("Adding citizen: %s on street ID: %d\n", name, street_id);
}

void delete_citizen(CyberCityDb *db, const char *name) {
    for (int i = 0; i < db->count; ++i) {
        if (strcmp(db->citizens[i].name, name) == 0) {
            printf("Removing citizen: %s\n", name);
            for (int j = i; j < db->count - 1; ++j) {
                db->citizens[j] = db->citizens[j + 1];
            }
            db->count--;
            return;
        }
    }
    fprintf(stderr, "Error: Citizen %s not found!\n", name);
}

void access_citizen(CyberCityDb *db, const char *name) {
    for (int i = 0; i < db->count; ++i) {
        if (strcmp(db->citizens[i].name, name) == 0) {
            db->citizens[i].last_accessed = time(NULL);
            printf("Accessing citizen: %s, Street ID: %d, Last Accessed: %s",
                   name, db->citizens[i].street_id, ctime(&db->citizens[i].last_accessed));
            return;
        }
    }
    fprintf(stderr, "Error: Citizen %s not found!\n", name);
}

void display_citizens(CyberCityDb *db) {
    printf("\nCurrent Citizens in Cyber City Database:\n");
    for (int i = 0; i < db->count; ++i) {
        printf("Citizen Name: %s, Street ID: %d\n",
               db->citizens[i].name, db->citizens[i].street_id);
    }
}

void run_simulation() {
    CyberCityDb db;
    initialize_db(&db);

    add_citizen(&db, "Neo", 101);
    add_citizen(&db, "Trinity", 102);
    add_citizen(&db, "Morpheus", 103);
    
    access_citizen(&db, "Neo");
    access_citizen(&db, "Trinity");

    display_citizens(&db);

    delete_citizen(&db, "Morpheus");

    display_citizens(&db);

    add_citizen(&db, "Misty", 104);
    add_citizen(&db, "Deckard", 105);

    for (int i = 0; i < 5; ++i) {
        add_citizen(&db, "CitizenX", 106 + i);
    }

    display_citizens(&db);

    for (int i = 0; i < db.count; ++i) {
        printf("Citizen %d last accessed on: %s", i + 1, ctime(&db.citizens[i].last_accessed));
    }
}

int main() {
    run_simulation();
    return 0;
}