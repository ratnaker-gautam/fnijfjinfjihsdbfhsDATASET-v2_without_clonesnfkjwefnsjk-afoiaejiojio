//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void get_date_time(char *date_time) {
    time_t rawtime;
    struct tm *timeinfo;

    time (&rawtime);
    timeinfo = localtime (&rawtime);

    strftime(date_time, sizeof(date_time), "%Y-%m-%d-%H-%M-%S", timeinfo);
}

void backup(const char *filename, const char *backup_dir) {
    char backup_name[1024];

    get_date_time(backup_name);

    snprintf(backup_name, sizeof(backup_name), "%s/%s-%s.bak", backup_dir, filename, backup_name);

    FILE *fp = fopen(filename, "rb");
    if (fp!= NULL) {
        FILE *fp2 = fopen(backup_name, "wb");
        if (fp2!= NULL) {
            fclose(fp);
            fclose(fp2);
        } else {
            perror("Error creating backup file");
        }
    } else {
        perror("Error opening file for backup");
    }
}

int restore(const char *filename, const char *backup_dir) {
    char backup_name[1024];

    get_date_time(backup_name);

    snprintf(backup_name, sizeof(backup_name), "%s/%s-%s.bak", backup_dir, filename, backup_name);

    FILE *fp = fopen(filename, "wb");
    if (fp!= NULL) {
        FILE *fp2 = fopen(backup_name, "rb");
        if (fp2!= NULL) {
            fclose(fp);
            fclose(fp2);
        } else {
            perror("Error opening backup file");
        }
    } else {
        perror("Error creating backup file");
    }

    return 0;
}

void delete_backup(const char *filename, const char *backup_dir) {
    char backup_name[1024];

    get_date_time(backup_name);

    snprintf(backup_name, sizeof(backup_name), "%s/%s-%s.bak", backup_dir, filename, backup_name);

    unlink(backup_name);
}

int main() {
    const char *filename = "test.txt";
    const char *backup_dir = "/tmp/backup";

    backup(filename, backup_dir);

    restore(filename, backup_dir);

    delete_backup(filename, backup_dir);

    return 0;
}