#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "common.h"

static void print_usage(const char *prog)
{
	fprintf(stderr, "Usage: %s [--uid N] [--text]\n", prog);
}

int main(int argc, char **argv)
{
	int i;
	int target_uid;
	int use_text;
	FILE *f;
	char line[LINE_BUF_SIZE];
	int found;
	int uid;
	int year;
	int month;
	int day;
	int age;
	int bracket;

	target_uid = (int)getuid();
	use_text = 0;

	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i], "--text") == 0) {
			use_text = 1;
			continue;
		}
		if (strcmp(argv[i], "--uid") == 0) {
			if (i + 1 >= argc) {
				print_usage(argv[0]);
				return 2;
			}
			if (!parse_uid_string(argv[i + 1], &target_uid)) {
				fprintf(stderr, "Invalid UID: %s\n", argv[i + 1]);
				return 2;
			}
			i++;
			continue;
		}

		print_usage(argv[0]);
		return 2;
	}

	f = fopen(OS_AGE_FILE, "r");
	if (f == NULL) {
		if (errno == ENOENT) {
			fprintf(stderr, "Age database not found: %s\n", OS_AGE_FILE);
		} else {
			fprintf(stderr, "Cannot open %s: %s\n", OS_AGE_FILE, strerror(errno));
		}
		return 1;
	}

	found = 0;
	while (fgets(line, sizeof(line), f) != NULL) {
		if (!parse_user_line(line, &uid, &year, &month, &day)) {
			continue;
		}
		if (uid == target_uid) {
			found = 1;
			break;
		}
	}

	if (ferror(f)) {
		fprintf(stderr, "Error while reading %s\n", OS_AGE_FILE);
		fclose(f);
		return 1;
	}
	fclose(f);

	if (!found) {
		fprintf(stderr, "No age entry for UID %d\n", target_uid);
		return 1;
	}

	if (!compute_age(year, month, day, &age)) {
		fprintf(stderr, "Cannot compute age for UID %d\n", target_uid);
		return 1;
	}

	bracket = age_to_bracket(age);
	if (use_text) {
		puts(bracket_to_text(bracket));
	} else {
		printf("%d\n", bracket);
	}

	return 0;
}
