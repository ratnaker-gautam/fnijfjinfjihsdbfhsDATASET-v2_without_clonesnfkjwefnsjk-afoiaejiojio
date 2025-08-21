//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A visionary CSV reader that transcends the limitations of ordinary programs.
// With an ethereal gaze, it peers into the depths of data, unveiling hidden patterns and insights.

typedef struct {
    char** rows;
    int num_rows;
    int num_cols;
} csv_t;

csv_t* csv_load(const char* filename) {
    // Open the file of celestial knowledge.
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open the file.");
        return NULL;
    }

    // Count the number of stars in the cosmic tapestry.
    int num_rows = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        num_rows++;
    }
    rewind(file);

    // Allocate a celestial structure to hold the cosmic data.
    csv_t* csv = malloc(sizeof(csv_t));
    csv->rows = malloc(sizeof(char*) * num_rows);
    csv->num_rows = num_rows;
    csv->num_cols = 0;

    // Extract the cosmic secrets from the file.
    int row = 0;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        // Split the row into celestial bodies.
        char* row_data = strdup(buffer);
        char* col = strtok(row_data, ",");
        while (col != NULL) {
            csv->num_cols++;
            csv->rows[row] = realloc(csv->rows[row], sizeof(char*) * csv->num_cols);
            csv->rows[row][csv->num_cols - 1] = strdup(col);
            col = strtok(NULL, ",");
        }
        free(row_data);
        row++;
    }

    // Close the portal to the cosmic realm.
    fclose(file);

    return csv;
}

void csv_print(csv_t* csv) {
    // Display the cosmic data in an orderly fashion.
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s,", csv->rows[i][j]);
        }
        puts("");
    }
}

void csv_free(csv_t* csv) {
    // Release the celestial data back to the cosmic void.
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            free(csv->rows[i][j]);
        }
        free(csv->rows[i]);
    }
    free(csv->rows);
    free(csv);
}

int main() {
    // Embark on a cosmic journey to retrieve ancient wisdom.
    csv_t* csv = csv_load("celestial_wisdom.csv");
    if (csv == NULL) {
        return 1;
    }

    // Gaze upon the cosmic data and unravel its secrets.
    csv_print(csv);

    // Return the celestial data to its cosmic home.
    csv_free(csv);

    return 0;
}