//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>

#define MAX_SIGS 1024
#define MAX_SIG_LEN 1024

struct sig_entry {
	char *name;
	char *sig;
	int sig_len;
};

struct sig_db {
	struct sig_entry *sigs;
	int num_sigs;
};

struct scan_result {
	char *file;
	struct sig_entry *sig;
};

void usage(char *progname) {
	fprintf(stderr, "Usage: %s [-d dir] [-s sigfile]\n", progname);
	exit(1);
}

int load_sigs(struct sig_db *db, char *sigfile) {
	FILE *fp;
	char line[MAX_SIG_LEN];
	int num_sigs = 0;

	fp = fopen(sigfile, "r");
	if (fp == NULL) {
		perror("fopen");
		return -1;
	}

	while (fgets(line, MAX_SIG_LEN, fp) != NULL) {
		char *name, *sig;

		name = strtok(line, ":");
		sig = strtok(NULL, ":");

		if (name == NULL || sig == NULL) {
			fprintf(stderr, "Invalid signature line: %s", line);
			continue;
		}

		db->sigs[num_sigs].name = strdup(name);
		db->sigs[num_sigs].sig = strdup(sig);
		db->sigs[num_sigs].sig_len = strlen(sig);

		num_sigs++;
	}

	fclose(fp);
	return num_sigs;
}

int scan_file(struct sig_db *db, char *file) {
	FILE *fp;
	char buf[MAX_SIG_LEN];
	int i;

	fp = fopen(file, "rb");
	if (fp == NULL) {
		perror("fopen");
		return -1;
	}

	while (fread(buf, 1, MAX_SIG_LEN, fp) > 0) {
		for (i = 0; i < db->num_sigs; i++) {
			if (memcmp(buf, db->sigs[i].sig, db->sigs[i].sig_len) == 0) {
				fclose(fp);
				return i;
			}
		}
	}

	fclose(fp);
	return -1;
}

int scan_dir(struct sig_db *db, char *dir) {
	DIR *dp;
	struct dirent *de;
	int num_infected = 0;

	dp = opendir(dir);
	if (dp == NULL) {
		perror("opendir");
		return -1;
	}

	while ((de = readdir(dp)) != NULL) {
		char *file;
		int infected;

		file = malloc(strlen(dir) + strlen(de->d_name) + 2);
		if (file == NULL) {
			perror("malloc");
			closedir(dp);
			return -1;
		}

		strcpy(file, dir);
		strcat(file, "/");
		strcat(file, de->d_name);

		infected = scan_file(db, file);
		if (infected >= 0) {
			printf("File %s is infected with %s\n", file, db->sigs[infected].name);
			num_infected++;
		}

		free(file);
	}

	closedir(dp);
	return num_infected;
}

int main(int argc, char **argv) {
	struct sig_db db;
	char *dir = NULL;
	char *sigfile = NULL;
	int opt;

	while ((opt = getopt(argc, argv, "d:s:")) != -1) {
		switch (opt) {
		case 'd':
			dir = optarg;
			break;
		case 's':
			sigfile = optarg;
			break;
		default:
			usage(argv[0]);
			break;
		}
	}

	if (sigfile == NULL) {
		fprintf(stderr, "No signature file specified\n");
		exit(1);
	}

	db.sigs = malloc(sizeof(struct sig_entry) * MAX_SIGS);
	if (db.sigs == NULL) {
		perror("malloc");
		exit(1);
	}

	db.num_sigs = load_sigs(&db, sigfile);
	if (db.num_sigs <= 0) {
		fprintf(stderr, "No signatures loaded\n");
		exit(1);
	}

	if (dir == NULL) {
		dir = ".";
	}

	scan_dir(&db, dir);

	return 0;
}