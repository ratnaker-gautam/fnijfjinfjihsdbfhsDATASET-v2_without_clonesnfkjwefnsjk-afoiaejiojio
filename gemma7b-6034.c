//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: Sherlock Holmes
// Consulting Detective Sherlock Holmes' CSV Reader

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Gather the suspects
    char **suspect_names = NULL;
    int num_suspects = 0;

    // Open the case file
    FILE *case_file = fopen("suspect_list.csv", "r");

    // Inspect the evidence
    if (case_file)
    {
        // Read the header row
        char header[100];
        fgets(header, 100, case_file);

        // Count the number of suspects
        char line[100];
        while (fgets(line, 100, case_file) != NULL)
        {
            num_suspects++;
        }

        // Allocate memory for the suspect names
        suspect_names = (char**)malloc(num_suspects * sizeof(char*));

        // Read the suspect names
        rewind(case_file);
        fgets(header, 100, case_file);
        for (int i = 0; i < num_suspects; i++)
        {
            suspect_names[i] = malloc(50);
            fgets(suspect_names[i], 50, case_file);
        }

        // Close the case file
        fclose(case_file);
    }

    // Analyze the evidence
    for (int i = 0; i < num_suspects; i++)
    {
        printf("Suspect %d: %s\n", i + 1, suspect_names[i]);
    }

    // Draw the conclusion
    printf("The culprit is... \n");
    // (In this case, you would insert your own deduction here)

    // Free the memory
    for (int i = 0; i < num_suspects; i++)
    {
        free(suspect_names[i]);
    }
    free(suspect_names);

    return 0;
}