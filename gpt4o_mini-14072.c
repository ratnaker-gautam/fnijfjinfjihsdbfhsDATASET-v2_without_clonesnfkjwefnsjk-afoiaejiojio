//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A logical premise to start our curious tale of databases.
void query_callback(void *data, int argc, char **argv, char **azColName) {
    printf("%s: ", (const char *)data);
    for (int i = 0; i < argc; i++) {
        printf("%s = %s ", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
}

// A curious function that creates a table, just like an artist creating a canvas.
void create_table(sqlite3 *db) {
    char *err_msg = 0;
    const char *sql = "CREATE TABLE IF NOT EXISTS Students "
                      "(ID INT PRIMARY KEY NOT NULL, "
                      "Name TEXT NOT NULL, "
                      "Grade INT NOT NULL);";

    // Here the canvas is prepared for artworks in the form of student data.
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Table created successfully.\n");
    }
}

// A whimsical function that inserts a student into our database, like planting seeds in fertile ground.
void insert_student(sqlite3 *db, int id, const char *name, int grade) {
    char *err_msg = 0;
    char sql[200];

    // Sprinkling a bit of magic with INSERT statements!
    snprintf(sql, sizeof(sql), "INSERT INTO Students (ID, Name, Grade) VALUES (%d, '%s', %d);", id, name, grade);
    
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Insert error: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Inserted student: ID = %d, Name = %s, Grade = %d\n", id, name, grade);
    }
}

// A wondrous function that queries the database, pulling the data like a magician revealing the secrets of the universe.
void query_students(sqlite3 *db) {
    const char *data = "Callback data";
    char *err_msg = 0;
    const char *sql = "SELECT * FROM Students;";

    int rc = sqlite3_exec(db, sql, query_callback, (void *)data, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Query error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// The mystical function that initializes the magic realm of SQLite and creates the database.
void initialize_db(sqlite3 **db) {
    int rc = sqlite3_open("students.db", db);

    // If magic fails, the program halts and the mysteries remain unsolved!
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(*db));
        exit(1);
    } else {
        printf("Opened database successfully.\n");
    }
}

int main() {
    sqlite3 *db;
    initialize_db(&db);
    create_table(db);

    // An array of students to be inserted into the canvas of our database.
    char *students[][3] = {
        {"Alice", "90"},
        {"Bob", "85"},
        {"Charlie", "78"},
        {"Diana", "92"},
        {"Eve", "88"}
    };
    
    // The act of inserting students into the mystical realm of data.
    for (int i = 0; i < sizeof(students) / sizeof(students[0]); i++) {
        insert_student(db, i + 1, students[i][0], atoi(students[i][1]));
    }

    // Our culmination: querying the enchanting garden of students!
    printf("\nList of students:\n");
    query_students(db);

    // The grand finale: closing the database and bidding farewell to our enchanted friends.
    sqlite3_close(db);
    return 0;
}