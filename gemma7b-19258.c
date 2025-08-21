//Gemma-7B DATASET v1.0 Category: Data recovery tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

int main()
{
    // The Case of the Missing Data
    char case_file[20] = "case.txt";
    FILE *fp = fopen(case_file, "r");
    if (fp == NULL)
    {
        return 1;
    }

    // Gather Evidence
    char evidence[1024] = "";
    fgets(evidence, 1024, fp);
    fclose(fp);

    // Analyze Evidence
    char suspect_name[256] = "";
    char suspect_address[512] = "";
    char crime_scene[256] = "";
    int i = 0;
    for (i = 0; evidence[i] != '\0'; i++)
    {
        // Extract suspect name
        if (evidence[i] >= 'a' && evidence[i] <= 'z')
        {
            suspect_name[i] = evidence[i];
        }

        // Extract suspect address
        if (evidence[i] >= 'A' && evidence[i] <= 'Z')
        {
            suspect_address[i] = evidence[i];
        }

        // Extract crime scene
        if (evidence[i] >= '0' && evidence[i] <= '9')
        {
            crime_scene[i] = evidence[i];
        }
    }

    // Present Findings
    printf("Suspect Name: %s\n", suspect_name);
    printf("Suspect Address: %s\n", suspect_address);
    printf("Crime Scene: %s\n", crime_scene);

    return 0;
}