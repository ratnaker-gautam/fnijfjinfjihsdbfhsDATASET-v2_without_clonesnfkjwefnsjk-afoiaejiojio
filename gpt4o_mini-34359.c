//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

#define DATABASE_NAME "shapeshifters.db"

void createDatabase() {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    rc = sqlite3_open(DATABASE_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }

    const char *sql = "CREATE TABLE IF NOT EXISTS Shapes("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "Name TEXT NOT NULL,"
                      "Type TEXT NOT NULL,"
                      "Ability TEXT NOT NULL);";

    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Table created successfully.\n");
    }

    sqlite3_close(db);
}

void insertShape(const char *name, const char *type, const char *ability) {
    sqlite3 *db;
    char *errMsg = 0;
    int rc;

    rc = sqlite3_open(DATABASE_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }

    char sql[256];
    snprintf(sql, sizeof(sql), "INSERT INTO Shapes (Name, Type, Ability) VALUES ('%s', '%s', '%s');",
             name, type, ability);

    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
    } else {
        printf("Shape inserted successfully: %s\n", name);
    }

    sqlite3_close(db);
}

void queryShapes() {
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int rc;

    rc = sqlite3_open(DATABASE_NAME, &db);
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }

    const char *sql = "SELECT ID, Name, Type, Ability FROM Shapes;";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to fetch data: %s\n", sqlite3_errmsg(db));
    } else {
        printf("Shape-Sifter Database:\n");
        printf("ID\tName\t\tType\t\tAbility\n");
        printf("----------------------------------------\n");
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const char *name = (const char *)sqlite3_column_text(stmt, 1);
            const char *type = (const char *)sqlite3_column_text(stmt, 2);
            const char *ability = (const char *)sqlite3_column_text(stmt, 3);
            printf("%d\t%s\t%s\t%s\n", id, name, type, ability);
        }
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
}

void shapeShift() {
    char name[50], type[50], ability[100];
    printf("Shape-Shift! To add a new shapeshifter, enter the details.\n");
    
    printf("Enter Shape Name: ");
    scanf("%49s", name);
    printf("Enter Shape Type: ");
    scanf("%49s", type);
    printf("Enter Shape Ability: ");
    scanf("%99s", ability);

    insertShape(name, type, ability);
}

int main() {
    createDatabase();
    shapeShift();
    queryShapes();
    return 0;
}