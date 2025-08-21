//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>
int main()
{
    // Open the input file
    FILE *fp = fopen("romeo.txt", "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }
    
    // Allocate memory for the output file
    char *output = (char*)malloc(sizeof(char)*1000);
    if (output == NULL)
    {
        printf("Error allocating memory.\n");
        fclose(fp);
        return 1;
    }
    
    // Read the input file line by line
    char line[1000];
    while (fgets(line, sizeof(line), fp)!= NULL)
    {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = '\0';
        
        // Convert all characters to lowercase
        for (int i = 0; i < strlen(line); i++)
        {
            line[i] = tolower(line[i]);
        }
        
        // Replace all instances of the word "love" with "Romeo"
        if (strstr(line, "love")!= NULL)
        {
            strcpy(output, line);
            strcat(output, "Romeo");
            strcat(output, " and Juliet\n");
        }
        else
        {
            strcpy(output, line);
            strcat(output, "\n");
        }
    }
    
    // Close the input file
    fclose(fp);
    
    // Write the output file
    FILE *fp2 = fopen("output.txt", "w");
    if (fp2 == NULL)
    {
        printf("Error opening output file.\n");
        free(output);
        return 1;
    }
    
    fwrite(output, sizeof(char), strlen(output), fp2);
    
    // Free the allocated memory
    free(output);
    
    // Close the output file
    fclose(fp2);
    
    return 0;
}