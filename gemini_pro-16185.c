//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    // Let's start by opening the CSV file with a cheerful greeting!
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("Oopsie! Couldn't open the CSV file. Maybe it's too shy?");
        return 1;
    } else {
        printf("Yay! We're ready to read the CSV file. Let's dive right in!\n");
    }

    // Now, let's create a buffer to store each line of the CSV file.
    // We'll choose a jolly size of 1024 bytes, because who doesn't love a big buffer?
    char buffer[1024];

    // Time to read the first line of the CSV file.
    // We'll use fgets() because it's like a magic wand that reads a line with just one wave!
    if (fgets(buffer, sizeof(buffer), fp) == NULL) {
        printf("Oops! Seems like the CSV file is empty. No data to read.");
        fclose(fp);
        return 1;
    }

    // Now that we have the first line, let's split it into tokens using strtok().
    // Think of strtok() as a happy chef chopping up the line into bite-sized pieces!
    char *token = strtok(buffer, ",");
    while (token != NULL) {
        // For each token, let's print a cheerful message!
        printf("Hooray! We found a token: %s\n", token);

        // And now, let's move on to the next token!
        token = strtok(NULL, ",");
    }

    // We've finished reading the first line, so let's keep the party going and read the rest of the lines!
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Let's split the line into tokens again using our trusty strtok().
        token = strtok(buffer, ",");
        while (token != NULL) {
            // And again, let's print a cheerful message for each token!
            printf("Woo-hoo! Another token: %s\n", token);

            // And of course, let's not forget to move on to the next token!
            token = strtok(NULL, ",");
        }
    }

    // We've reached the end of the CSV file, so let's close it with a happy farewell!
    fclose(fp);
    printf("Ta-da! We've read the entire CSV file. What a joyous journey it has been!\n");

    return 0;
}