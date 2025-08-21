//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16

int main() {
    char key[KEY_LENGTH];
    char filename[100];
    char input_file[100], output_file[100];
    char ch;
    int i, j, k, n;
    FILE *fp_in, *fp_out;

    // generate key
    for (i = 0; i < KEY_LENGTH; i++) {
        ch = rand() % 26 + 'a';
        key[i] = ch;
    }

    // get filename
    printf("Enter filename: ");
    scanf("%s", filename);

    // create input and output file names
    strcpy(input_file, filename);
    strcat(input_file, ".enc");
    strcpy(output_file, filename);
    strcat(output_file, ".dec");

    // open input file
    fp_in = fopen(input_file, "rb");
    if (fp_in == NULL) {
        printf("Error: input file not found.\n");
        exit(1);
    }

    // open output file
    fp_out = fopen(output_file, "wb");
    if (fp_out == NULL) {
        printf("Error: output file could not be created.\n");
        exit(1);
    }

    // read input file
    n = fread(key, 1, KEY_LENGTH, fp_in);
    if (n!= KEY_LENGTH) {
        printf("Error: invalid key length.\n");
        exit(1);
    }

    // encrypt file
    for (i = 0; i < n; i++) {
        if (isalpha(key[i])) {
            key[i] = toupper(key[i]);
        }
    }

    rewind(fp_in);
    while ((ch = fgetc(fp_in))!= EOF) {
        if (isalpha(ch)) {
            k = tolower(ch) - 'a';
            j = 0;
            while (key[j]!= '\0') {
                if (isalpha(key[j])) {
                    k = (k + key[j] - 'a') % 26 + 'a';
                }
                j++;
            }
            fputc(k, fp_out);
        } else {
            fputc(ch, fp_out);
        }
    }

    // close files
    fclose(fp_in);
    fclose(fp_out);

    // print success message
    printf("File encrypted successfully!\n");

    return 0;
}