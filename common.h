#ifndef COMMON_H
#define COMMON_H

#define OS_AGE_DIR "/etc/os-age"
#define OS_AGE_FILE "/etc/os-age/users"

#define AGE_BRACKET_CHILD 0
#define AGE_BRACKET_TEEN_YOUNG 1
#define AGE_BRACKET_TEEN_OLD 2
#define AGE_BRACKET_ADULT 3

#define LINE_BUF_SIZE 256

int parse_uid_string(const char *s, int *out_uid);
int parse_birthdate(const char *s, int *year, int *month, int *day);
int parse_user_line(const char *line, int *uid, int *year, int *month, int *day);
int validate_date(int year, int month, int day);
int compute_age(int year, int month, int day, int *out_age);
int age_to_bracket(int age);
const char *bracket_to_text(int bracket);

#endif
