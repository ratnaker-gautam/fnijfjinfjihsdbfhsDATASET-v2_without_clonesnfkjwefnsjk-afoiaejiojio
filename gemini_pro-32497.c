//GEMINI-pro DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print the contents of a file
void print_file(FILE *fp) {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
    }
}

// Function to count the number of lines in a file
int count_lines(FILE *fp) {
    int count = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp)) {
        count++;
    }
    return count;
}

// Function to copy the contents of one file to another
void copy_file(FILE *fp1, FILE *fp2) {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp1)) {
        fputs(buffer, fp2);
    }
}

// Function to reverse the contents of a file
void reverse_file(FILE *fp) {
    char buffer[1024];
    char *reversed_buffer;
    int i, j;

    // Get the length of the file
    int length = count_lines(fp);

    // Allocate memory for the reversed buffer
    reversed_buffer = malloc(length * sizeof(char));

    // Read the file into the buffer
    fseek(fp, 0, SEEK_SET);
    while (fgets(buffer, sizeof(buffer), fp)) {
        // Append the buffer to the reversed buffer
        for (i = 0, j = strlen(buffer) - 1; i < strlen(buffer); i++, j--) {
            reversed_buffer[i] = buffer[j];
        }
    }

    // Write the reversed buffer to the file
    fseek(fp, 0, SEEK_SET);
    fputs(reversed_buffer, fp);

    // Free the memory allocated for the reversed buffer
    free(reversed_buffer);
}

// Function to encrypt the contents of a file using a simple XOR cipher
void encrypt_file(FILE *fp, char *key) {
    char buffer[1024];
    int i;

    // Read the file into the buffer
    fseek(fp, 0, SEEK_SET);
    while (fgets(buffer, sizeof(buffer), fp)) {
        // Encrypt the buffer using the XOR cipher
        for (i = 0; i < strlen(buffer); i++) {
            buffer[i] ^= key[i % strlen(key)];
        }

        // Write the encrypted buffer to the file
        fseek(fp, 0, SEEK_SET);
        fputs(buffer, fp);
    }
}

// Function to decrypt the contents of a file using a simple XOR cipher
void decrypt_file(FILE *fp, char *key) {
    char buffer[1024];
    int i;

    // Read the file into the buffer
    fseek(fp, 0, SEEK_SET);
    while (fgets(buffer, sizeof(buffer), fp)) {
        // Decrypt the buffer using the XOR cipher
        for (i = 0; i < strlen(buffer); i++) {
            buffer[i] ^= key[i % strlen(key)];
        }

        // Write the decrypted buffer to the file
        fseek(fp, 0, SEEK_SET);
        fputs(buffer, fp);
    }
}

int main() {
    FILE *fp;
    char filename[100];
    int choice;

    // Get the filename from the user
    printf("Enter the filename: ");
    scanf("%s", filename);

    // Open the file
    fp = fopen(filename, "r+");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }

    // Get the user's choice
    printf("Choose an option:\n");
    printf("1. Print the contents of the file\n");
    printf("2. Count the number of lines in the file\n");
    printf("3. Copy the contents of one file to another\n");
    printf("4. Reverse the contents of a file\n");
    printf("5. Encrypt the contents of a file using a simple XOR cipher\n");
    printf("6. Decrypt the contents of a file using a simple XOR cipher\n");
    printf("7. Exit\n");
    scanf("%d", &choice);

    // Perform the selected operation
    switch (choice) {
        case 1:
            print_file(fp);
            break;
        case 2:
            printf("The number of lines in the file is %d\n", count_lines(fp));
            break;
        case 3:
            FILE *fp2;
            char filename2[100];
            printf("Enter the filename of the destination file: ");
            scanf("%s", filename2);
            fp2 = fopen(filename2, "w");
            if (fp2 == NULL) {
                printf("Error opening file %s\n", filename2);
                return 1;
            }
            copy_file(fp, fp2);
            fclose(fp2);
            break;
        case 4:
            reverse_file(fp);
            break;
        case 5:
            char key[100];
            printf("Enter the encryption key: ");
            scanf("%s", key);
            encrypt_file(fp, key);
            break;
        case 6:
            char key2[100];
            printf("Enter the decryption key: ");
            scanf("%s", key2);
            decrypt_file(fp, key2);
            break;
        case 7:
            fclose(fp);
            return 0;
        default:
            printf("Invalid choice\n");
            break;
    }

    // Close the file
    fclose(fp);

    return 0;
}