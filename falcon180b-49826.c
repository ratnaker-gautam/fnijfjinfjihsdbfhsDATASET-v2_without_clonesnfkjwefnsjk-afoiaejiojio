//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REC_NUM 10
#define MAX_REC_LEN 50

typedef struct {
    char data[MAX_REC_LEN];
    int rec_num;
} Record;

typedef struct {
    Record records[MAX_REC_NUM];
    int num_recs;
} Database;

void init_database(Database *db) {
    db->num_recs = 0;
    for (int i = 0; i < MAX_REC_NUM; i++) {
        db->records[i].rec_num = -1;
    }
}

int add_record(Database *db, char *data) {
    if (db->num_recs >= MAX_REC_NUM) {
        return -1;
    }
    Record *rec = &db->records[db->num_recs];
    strncpy(rec->data, data, MAX_REC_LEN);
    rec->rec_num = db->num_recs;
    db->num_recs++;
    return rec->rec_num;
}

int search_record(Database *db, char *data) {
    for (int i = 0; i < db->num_recs; i++) {
        Record *rec = &db->records[i];
        if (strcmp(rec->data, data) == 0) {
            return rec->rec_num;
        }
    }
    return -1;
}

void print_record(Record *rec) {
    printf("Record %d: %s\n", rec->rec_num, rec->data);
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_recs; i++) {
        print_record(&db->records[i]);
    }
}

int main() {
    Database db;
    init_database(&db);
    add_record(&db, "Hello World");
    add_record(&db, "Minimalist C Program");
    print_database(&db);
    int rec_num = search_record(&db, "Minimalist C Program");
    if (rec_num!= -1) {
        print_record(&db.records[rec_num]);
    }
    return 0;
}