#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "common.h"
#include "set-age.h"

static int ensure_data_dir(void)
{
    if (mkdir(OS_AGE_DIR, 0755) == 0) {
        return 1;
    }
    if (errno == EEXIST) {
        return 1;
    }
    return 0;
}

int upsert_age_entry(const char *file_path, int target_uid, int year, int month, int day)
{
    FILE *in;
    FILE *out;
    char tmp_path[512];
    char line[LINE_BUF_SIZE];
    int found;
    int line_uid;
    int line_year;
    int line_month;
    int line_day;

    if (file_path == NULL) {
        return 0;
    }

    if (strlen(file_path) + 4 >= sizeof(tmp_path)) {
        return 0;
    }
    strcpy(tmp_path, file_path);
    strcat(tmp_path, ".tmp");

    in = fopen(file_path, "r");
    if (in == NULL && errno != ENOENT) {
        return 0;
    }

    out = fopen(tmp_path, "w");
    if (out == NULL) {
        if (in != NULL) {
            fclose(in);
        }
        return 0;
    }

    found = 0;
    if (in != NULL) {
        while (fgets(line, sizeof(line), in) != NULL) {
            if (parse_user_line(line, &line_uid, &line_year, &line_month, &line_day) && line_uid == target_uid) {
                if (fprintf(out, "%d;%04d-%02d-%02d\n", target_uid, year, month, day) < 0) {
                    fclose(in);
                    fclose(out);
                    unlink(tmp_path);
                    return 0;
                }
                found = 1;
            } else {
                if (fputs(line, out) == EOF) {
                    fclose(in);
                    fclose(out);
                    unlink(tmp_path);
                    return 0;
                }
            }
        }

        if (ferror(in)) {
            fclose(in);
            fclose(out);
            unlink(tmp_path);
            return 0;
        }

        fclose(in);
    }

    if (!found) {
        if (fprintf(out, "%d;%04d-%02d-%02d\n", target_uid, year, month, day) < 0) {
            fclose(out);
            unlink(tmp_path);
            return 0;
        }
    }

    if (fclose(out) != 0) {
        unlink(tmp_path);
        return 0;
    }

    if (rename(tmp_path, file_path) != 0) {
        unlink(tmp_path);
        return 0;
    }

    if (chmod(file_path, 0644) != 0) {
        return 0;
    }

    return 1;
}

static void print_usage(const char *prog)
{
    fprintf(stderr, "Usage: %s UID YYYY-MM-DD\n", prog);
}

int main(int argc, char **argv)
{
    int uid;
    int year;
    int month;
    int day;

    if (geteuid() != 0) {
        fprintf(stderr, "set-age must be run as root (use sudo).\n");
        return 1;
    }

    if (argc != 3) {
        print_usage(argv[0]);
        return 2;
    }

    if (!parse_uid_string(argv[1], &uid)) {
        fprintf(stderr, "Invalid UID: %s\n", argv[1]);
        return 2;
    }

    if (!parse_birthdate(argv[2], &year, &month, &day)) {
        fprintf(stderr, "Invalid birthdate: %s (expected YYYY-MM-DD)\n", argv[2]);
        return 2;
    }

    if (!ensure_data_dir()) {
        fprintf(stderr, "Cannot create/access %s: %s\n", OS_AGE_DIR, strerror(errno));
        return 1;
    }

    if (!upsert_age_entry(OS_AGE_FILE, uid, year, month, day)) {
        fprintf(stderr, "Failed to update %s: %s\n", OS_AGE_FILE, strerror(errno));
        return 1;
    }

    return 0;
}
