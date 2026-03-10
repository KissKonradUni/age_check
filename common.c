#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "common.h"

static int is_leap_year(int year)
{
    if (year % 400 == 0) {
        return 1;
    }
    if (year % 100 == 0) {
        return 0;
    }
    return (year % 4 == 0);
}

int validate_date(int year, int month, int day)
{
    int max_day;
    static const int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (year < 1900 || year > 9999) {
        return 0;
    }
    if (month < 1 || month > 12) {
        return 0;
    }

    max_day = days_in_month[month - 1];
    if (month == 2 && is_leap_year(year)) {
        max_day = 29;
    }

    if (day < 1 || day > max_day) {
        return 0;
    }

    return 1;
}

int parse_uid_string(const char *s, int *out_uid)
{
    char *endptr;
    long parsed;

    if (s == NULL || out_uid == NULL) {
        return 0;
    }

    errno = 0;
    parsed = strtol(s, &endptr, 10);
    if (errno != 0 || *s == '\0' || *endptr != '\0') {
        return 0;
    }
    if (parsed < 0 || parsed > 2147483647L) {
        return 0;
    }

    *out_uid = (int)parsed;
    return 1;
}

int parse_birthdate(const char *s, int *year, int *month, int *day)
{
    int y;
    int m;
    int d;
    int consumed;

    if (s == NULL || year == NULL || month == NULL || day == NULL) {
        return 0;
    }

    if (sscanf(s, "%d-%d-%d%n", &y, &m, &d, &consumed) != 3) {
        return 0;
    }
    if (s[consumed] != '\0') {
        return 0;
    }
    if (!validate_date(y, m, d)) {
        return 0;
    }

    *year = y;
    *month = m;
    *day = d;
    return 1;
}

int parse_user_line(const char *line, int *uid, int *year, int *month, int *day)
{
    int parsed_uid;
    int y;
    int m;
    int d;
    int consumed;

    if (line == NULL || uid == NULL || year == NULL || month == NULL || day == NULL) {
        return 0;
    }

    if (sscanf(line, " %d;%d-%d-%d%n", &parsed_uid, &y, &m, &d, &consumed) != 4) {
        return 0;
    }

    while (line[consumed] == ' ' || line[consumed] == '\t' || line[consumed] == '\r') {
        consumed++;
    }
    if (line[consumed] != '\n' && line[consumed] != '\0') {
        return 0;
    }

    if (parsed_uid < 0 || !validate_date(y, m, d)) {
        return 0;
    }

    *uid = parsed_uid;
    *year = y;
    *month = m;
    *day = d;
    return 1;
}

int compute_age(int year, int month, int day, int *out_age)
{
    time_t now;
    struct tm *tm_now;
    int age;

    if (out_age == NULL) {
        return 0;
    }

    now = time((time_t *)0);
    if (now == (time_t)-1) {
        return 0;
    }

    tm_now = localtime(&now);
    if (tm_now == NULL) {
        return 0;
    }

    age = (tm_now->tm_year + 1900) - year;
    if ((tm_now->tm_mon + 1) < month || ((tm_now->tm_mon + 1) == month && tm_now->tm_mday < day)) {
        age--;
    }

    if (age < 0) {
        return 0;
    }

    *out_age = age;
    return 1;
}

int age_to_bracket(int age)
{
    if (age < 13) {
        return AGE_BRACKET_CHILD;
    }
    if (age <= 15) {
        return AGE_BRACKET_TEEN_YOUNG;
    }
    if (age <= 17) {
        return AGE_BRACKET_TEEN_OLD;
    }
    return AGE_BRACKET_ADULT;
}

const char *bracket_to_text(int bracket)
{
    if (bracket == AGE_BRACKET_CHILD) {
        return "child";
    }
    if (bracket == AGE_BRACKET_TEEN_YOUNG) {
        return "teen_13_15";
    }
    if (bracket == AGE_BRACKET_TEEN_OLD) {
        return "teen_16_17";
    }
    if (bracket == AGE_BRACKET_ADULT) {
        return "adult";
    }
    return "unknown";
}
