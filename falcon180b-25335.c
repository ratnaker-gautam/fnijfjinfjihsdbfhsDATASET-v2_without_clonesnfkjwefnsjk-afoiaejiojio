//Falcon-180B DATASET v1.0 Category: Database querying ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define MAX_QUERY_LENGTH 1024

typedef struct {
    char *name;
    int age;
} Person;

static int callback(void *data, int argc, char **argv, char **azColName) {
    Person *person = (Person *)data;
    if (argc == 2) {
        strcpy(person->name, argv[0]? argv[0] : "");
        person->age = atoi(argv[1]);
    }
    return 0;
}

void execute_query(sqlite3 *db, const char *query) {
    char *zErrMsg = 0;
    int rc;

    rc = sqlite3_exec(db, query, callback, 0, &zErrMsg);

    if (rc!= SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", zErrMsg);
        sqlite3_free(zErrMsg);
    } else {
        fprintf(stdout, "Query executed successfully\n");
    }
}

void create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER);";
    execute_query(db, sql);
}

void insert_person(sqlite3 *db, const char *name, int age) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, MAX_QUERY_LENGTH, "INSERT INTO people (name, age) VALUES ('%s', %d);", name, age);
    execute_query(db, sql);
}

void update_person(sqlite3 *db, int id, const char *name, int age) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, MAX_QUERY_LENGTH, "UPDATE people SET name='%s', age=%d WHERE id=%d;", name, age, id);
    execute_query(db, sql);
}

void delete_person(sqlite3 *db, int id) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, MAX_QUERY_LENGTH, "DELETE FROM people WHERE id=%d;", id);
    execute_query(db, sql);
}

void select_person(sqlite3 *db, int id) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, MAX_QUERY_LENGTH, "SELECT * FROM people WHERE id=%d;", id);
    execute_query(db, sql);
}

void select_all_people(sqlite3 *db) {
    char sql[MAX_QUERY_LENGTH];
    snprintf(sql, MAX_QUERY_LENGTH, "SELECT * FROM people;");
    execute_query(db, sql);
}

int main() {
    sqlite3 *db;
    int rc;

    rc = sqlite3_open("test.db", &db);

    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    create_table(db);

    insert_person(db, "John Doe", 30);
    insert_person(db, "Jane Doe", 28);

    update_person(db, 1, "John Smith", 35);

    delete_person(db, 2);

    select_person(db, 1);

    select_all_people(db);

    sqlite3_close(db);

    return 0;
}