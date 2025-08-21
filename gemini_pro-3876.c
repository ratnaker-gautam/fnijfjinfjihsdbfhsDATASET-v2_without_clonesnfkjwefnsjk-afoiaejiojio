//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A virtual world where data resides, waiting to be queried
sqlite3 *db;

// A mystical portal to open the virtual world
int open_db(const char *path) {
    int rc = sqlite3_open(path, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    return 0;
}

// A chant to close the virtual world
void close_db() {
    sqlite3_close(db);
}

// A spell to summon data from the virtual world
int query_db(const char *sql) {
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // Step through the results
    }
    sqlite3_finalize(stmt);
    return 0;
}

// A ritual to create a table in the virtual world
int create_table(const char *sql) {
    int rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error creating table: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    return 0;
}

// A incantation to insert data into the virtual world
int insert_data(const char *sql) {
    int rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error inserting data: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    return 0;
}

// A divination to retrieve data from the virtual world
int retrieve_data(const char *sql) {
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // Extract data from the results
    }
    sqlite3_finalize(stmt);
    return 0;
}

// A purification ritual to delete data from the virtual world
int delete_data(const char *sql) {
    int rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error deleting data: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    return 0;
}

// A grand invocation to perform multiple operations on the virtual world
int execute_queries(const char *sql) {
    char *errmsg;
    int rc = sqlite3_exec(db, sql, NULL, NULL, &errmsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error executing queries: %s\n", errmsg);
        sqlite3_free(errmsg);
        return -1;
    }
    return 0;
}

// A command to list all tables in the virtual world
int list_tables() {
    int rc = sqlite3_exec(db, "SELECT name FROM sqlite_master WHERE type='table'", NULL, NULL, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error listing tables: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    return 0;
}

int main() {
    // Begin the ritual
    if (open_db("database.db") != 0) {
        return -1;
    }

    // Create the sacred space
    if (create_table("CREATE TABLE users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)") != 0) {
        return -1;
    }

    // Summon the entities
    if (insert_data("INSERT INTO users (name, age) VALUES ('John', 30), ('Mary', 25), ('Bob', 40)") != 0) {
        return -1;
    }

    // Divine the secrets
    if (retrieve_data("SELECT * FROM users") != 0) {
        return -1;
    }

    // Purify the realm
    if (delete_data("DELETE FROM users WHERE age < 30") != 0) {
        return -1;
    }

    // Conjure the grand spell
    if (execute_queries("BEGIN TRANSACTION; INSERT INTO users (name, age) VALUES ('Alice', 20); INSERT INTO users (name, age) VALUES ('Tom', 35); COMMIT;") != 0) {
        return -1;
    }

    // Reveal the hidden knowledge
    if (list_tables() != 0) {
        return -1;
    }

    // Close the portal
    close_db();

    return 0;
}