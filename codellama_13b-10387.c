//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: portable
// Database querying example program in a portable style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sqlite3.h>
#endif

#define MAX_BUF_SIZE 1024

int main(int argc, char **argv) {
    // Check command line arguments
    if (argc != 3) {
        printf("Usage: %s <database_file> <query>\n", argv[0]);
        return 1;
    }

    // Open database file
#ifdef _WIN32
    HANDLE hFile = CreateFile(argv[1], GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        printf("Error opening database file\n");
        return 1;
    }
#else
    sqlite3 *db;
    if (sqlite3_open(argv[1], &db)) {
        printf("Error opening database file\n");
        return 1;
    }
#endif

    // Prepare query
#ifdef _WIN32
    HANDLE hQuery = CreateFile(argv[2], GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (hQuery == INVALID_HANDLE_VALUE) {
        printf("Error preparing query\n");
        return 1;
    }
#else
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, argv[2], -1, &stmt, NULL)) {
        printf("Error preparing query\n");
        return 1;
    }
#endif

    // Execute query
#ifdef _WIN32
    DWORD dwRead;
    char buf[MAX_BUF_SIZE];
    if (!ReadFile(hQuery, buf, MAX_BUF_SIZE, &dwRead, NULL)) {
        printf("Error reading query result\n");
        return 1;
    }
#else
    sqlite3_step(stmt);
    while (sqlite3_column_type(stmt, 0) != SQLITE_NULL) {
        printf("%s\n", sqlite3_column_text(stmt, 0));
        sqlite3_step(stmt);
    }
#endif

    // Clean up
#ifdef _WIN32
    CloseHandle(hFile);
    CloseHandle(hQuery);
#else
    sqlite3_finalize(stmt);
    sqlite3_close(db);
#endif

    return 0;
}