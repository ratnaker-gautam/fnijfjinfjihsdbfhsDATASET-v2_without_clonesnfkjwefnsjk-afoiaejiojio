//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

int create_table(sqlite3 *db) {
    const char *sql = "CREATE TABLE IF NOT EXISTS Students ("
                      "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "Name TEXT NOT NULL,"
                      "Age INTEGER NOT NULL,"
                      "Grade TEXT NOT NULL);";
    char *errMsg = 0;

    if (sqlite3_exec(db, sql, 0, 0, &errMsg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", errMsg);
        sqlite3_free(errMsg);
        return 1;
    }
    return 0;
}

int insert_student(sqlite3 *db, const char *name, int age, const char *grade) {
    const char *sql = "INSERT INTO Students (Name, Age, Grade) VALUES (?, ?, ?);";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement\n");
        return 1;
    }

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, age);
    sqlite3_bind_text(stmt, 3, grade, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return 1;
    }

    sqlite3_finalize(stmt);
    return 0;
}

void display_students(sqlite3 *db) {
    const char *sql = "SELECT ID, Name, Age, Grade FROM Students;";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement\n");
        return;
    }

    printf("ID\tName\t\tAge\tGrade\n");
    printf("--------------------------------------\n");

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char *name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        const unsigned char *grade = sqlite3_column_text(stmt, 3);
        
        printf("%d\t%s\t\t%d\t%s\n", id, name, age, grade);
    }

    sqlite3_finalize(stmt);
}

int main() {
    sqlite3 *db;
    int exitCode;

    // Open the database (or create it if it doesn't exist)
    exitCode = sqlite3_open("school.db", &db);

    if (exitCode) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return(0);
    } else {
        fprintf(stderr, "Opened database successfully\n");
    }

    // Create table
    if (create_table(db) != 0) {
        sqlite3_close(db);
        return 1;
    }

    // Insert sample data
    insert_student(db, "Alice", 20, "A");
    insert_student(db, "Bob", 22, "B");
    insert_student(db, "Charlie", 23, "C");

    // Display students
    display_students(db);

    // Close the database
    sqlite3_close(db);
    return 0;
}