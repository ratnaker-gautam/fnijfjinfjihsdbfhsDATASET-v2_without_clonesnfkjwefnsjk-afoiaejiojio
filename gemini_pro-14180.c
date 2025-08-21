//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

// A custom data structure to represent a scientific experiment
typedef struct {
    int id;
    char *name;
    char *description;
    float temperature;
    float pressure;
    float humidity;
} experiment_t;

// A function to print the details of an experiment
void print_experiment(experiment_t *experiment) {
    printf("Experiment ID: %d\n", experiment->id);
    printf("Name: %s\n", experiment->name);
    printf("Description: %s\n", experiment->description);
    printf("Temperature: %.2f\n", experiment->temperature);
    printf("Pressure: %.2f\n", experiment->pressure);
    printf("Humidity: %.2f\n", experiment->humidity);
}

int main() {
    // Open the database connection
    sqlite3 *db;
    int rc = sqlite3_open("experiments.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    // Prepare the SQL statement to query the database
    sqlite3_stmt *stmt;
    const char *sql = "SELECT * FROM experiments WHERE temperature > 20.0 AND pressure > 100.0";
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return 1;
    }

    // Execute the SQL statement
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        // Retrieve the experiment data from the result set
        experiment_t experiment;
        experiment.id = sqlite3_column_int(stmt, 0);
        experiment.name = (char *) sqlite3_column_text(stmt, 1);
        experiment.description = (char *) sqlite3_column_text(stmt, 2);
        experiment.temperature = sqlite3_column_double(stmt, 3);
        experiment.pressure = sqlite3_column_double(stmt, 4);
        experiment.humidity = sqlite3_column_double(stmt, 5);

        // Print the experiment details
        print_experiment(&experiment);
    }

    // Finalize the SQL statement
    sqlite3_finalize(stmt);

    // Close the database connection
    sqlite3_close(db);

    return 0;
}