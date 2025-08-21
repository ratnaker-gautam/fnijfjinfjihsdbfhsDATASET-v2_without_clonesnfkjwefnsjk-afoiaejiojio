//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define DATABASE_SIZE 100
#define MAX_RECORDS 20

struct record {
    char name[20];
    char address[40];
    int age;
};

struct database {
    struct record records[DATABASE_SIZE];
    int current_record;
};

void init_database(struct database *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].address[0] = '\0';
        db->records[i].age = 0;
    }
    db->current_record = 0;
}

void add_record(struct database *db, char *name, char *address, int age) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (db->records[i].name[0] == '\0') {
            strcpy(db->records[i].name, name);
            strcpy(db->records[i].address, address);
            db->records[i].age = age;
            break;
        }
    }
    if (i == DATABASE_SIZE) {
        printf("Database full! Please delete some records before adding more.\n");
        return;
    }
    db->current_record = i;
}

void display_record(struct database *db) {
    printf("Current record: %s %s %d\n",
           db->records[db->current_record].name,
           db->records[db->current_record].address,
           db->records[db->current_record].age);
}

int main() {
    struct database db;
    char name[20];
    char address[40];
    int age;

    init_database(&db);

    printf("Welcome to the retro-style database simulator!\n");

    while (1) {
        printf("Enter name: ");
        fgets(name, 20, stdin);
        printf("Enter address: ");
        fgets(address, 40, stdin);
        printf("Enter age: ");
        scanf("%d", &age);

        add_record(&db, name, address, age);

        display_record(&db);

        printf("Do you want to add another record? (y/n): ");
        char ch = getchar();
        if (ch == 'n') break;
    }

    return 0;
}