//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// Callback function to display results
static int callback(void *data, int argc, char **argv, char **azColName) {
    int i;
    for (i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// Function to execute a SQL statement and fetch results
void execute_query(sqlite3 *db, const char *sql) {
    char *err_msg = 0;

    // Execute SQL statement
    int rc = sqlite3_exec(db, sql, callback, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Function to create the database and tables
void create_database(sqlite3 **db) {
    int rc = sqlite3_open("example.db", db);
    
    if (rc) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(*db));
        exit(1);
    }

    const char *sql = "CREATE TABLE IF NOT EXISTS Students("
                      "Id INT PRIMARY KEY NOT NULL, "
                      "Name TEXT NOT NULL, "
                      "Age INT NOT NULL);"
                      "CREATE TABLE IF NOT EXISTS Courses("
                      "Id INT PRIMARY KEY NOT NULL, "
                      "Title TEXT NOT NULL);"
                      "CREATE TABLE IF NOT EXISTS Enrollments("
                      "StudentId INT NOT NULL, "
                      "CourseId INT NOT NULL, "
                      "FOREIGN KEY(StudentId) REFERENCES Students(Id), "
                      "FOREIGN KEY(CourseId) REFERENCES Courses(Id));";

    char *err_msg = 0;
    rc = sqlite3_exec(*db, sql, 0, 0, &err_msg);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
}

// Function to insert data into the tables
void insert_data(sqlite3 *db) {
    const char *insert_students = "INSERT INTO Students (Id, Name, Age) VALUES (1, 'Alice', 20);"
                                  "INSERT INTO Students (Id, Name, Age) VALUES (2, 'Bob', 22);"
                                  "INSERT INTO Students (Id, Name, Age) VALUES (3, 'Charlie', 21);";
    
    const char *insert_courses = "INSERT INTO Courses (Id, Title) VALUES (1, 'Computer Science');"
                                 "INSERT INTO Courses (Id, Title) VALUES (2, 'Mathematics');"
                                 "INSERT INTO Courses (Id, Title) VALUES (3, 'Physics');";

    const char *insert_enrollments = "INSERT INTO Enrollments (StudentId, CourseId) VALUES (1, 1);"
                                     "INSERT INTO Enrollments (StudentId, CourseId) VALUES (1, 2);"
                                     "INSERT INTO Enrollments (StudentId, CourseId) VALUES (2, 2);"
                                     "INSERT INTO Enrollments (StudentId, CourseId) VALUES (3, 3);";

    execute_query(db, insert_students);
    execute_query(db, insert_courses);
    execute_query(db, insert_enrollments);
}

// Function to query and retrieve student enrollments
void query_enrollments(sqlite3 *db) {
    const char *sql = "SELECT Students.Name, Courses.Title FROM Enrollments "
                      "JOIN Students ON Students.Id = Enrollments.StudentId "
                      "JOIN Courses ON Courses.Id = Enrollments.CourseId;";

    execute_query(db, sql);
}

// Main function
int main() {
    sqlite3 *db;
    
    create_database(&db);
    insert_data(db);

    printf("Student Enrollments:\n");
    query_enrollments(db);

    // Close the database connection
    sqlite3_close(db);
    
    return 0;
}