/* Official question Q130:
Store multiple student records (name, roll number, marks) into a file using fprintf(). Then read them using fscanf() and display each record.
*/
#ifndef __USE_MINGW_ANSI_STDIO
#define __USE_MINGW_ANSI_STDIO 1
#endif
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define LLONG_SPECIFIER "I64"
#else
#define LLONG_SPECIFIER "ll"
#endif


int checked_add_ll(long long a, long long b, long long *result) {
    if ((b > 0 && a > LLONG_MAX - b) || (b < 0 && a < LLONG_MIN - b)) return 0;
    *result = a + b;
    return 1;
}

int checked_sub_ll(long long a, long long b, long long *result) {
    if ((b > 0 && a < LLONG_MIN + b) || (b < 0 && a > LLONG_MAX + b)) return 0;
    *result = a - b;
    return 1;
}

int checked_mul_ll(long long a, long long b, long long *result) {
    if (a > 0) {
        if ((b > 0 && a > LLONG_MAX / b) || (b < 0 && b < LLONG_MIN / a)) return 0;
    } else if (a < 0) {
        if ((b > 0 && a < LLONG_MIN / b) || (b < 0 && b < LLONG_MAX / a)) return 0;
    }
    *result = a * b;
    return 1;
}

static int parse_signed(const char *text, long long *value) {
    char *end;
    long long parsed;
    errno = 0;
    parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') return 0;
    *value = parsed;
    return 1;
}

static int parse_unsigned(const char *text, unsigned long long *value) {
    char *end;
    unsigned long long parsed;
    if (text[0] == '-') return 0;
    errno = 0;
    parsed = strtoull(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') return 0;
    *value = parsed;
    return 1;
}

int read_long_long(long long *value) {
    char text[128];
    return scanf("%127s", text) == 1 && parse_signed(text, value);
}

int read_unsigned_long_long(unsigned long long *value) {
    char text[128];
    return scanf("%127s", text) == 1 && parse_unsigned(text, value);
}

int read_file_long_long(FILE *file, long long *value) {
    char text[128];
    int result = fscanf(file, "%127s", text);
    if (result == EOF) return feof(file) ? 0 : -1;
    if (result != 1) return -1;
    return parse_signed(text, value) ? 1 : -1;
}

int main(void) {
    struct Student { char name[64]; int roll; double marks; };
    struct Student students[100], student;
    int count, i;
    FILE *file;
    if (scanf("%d", &count) != 1 || count < 1 || count > 100) return 1;
    for (i = 0; i < count; ++i) if (scanf("%63s %d %lf", students[i].name, &students[i].roll, &students[i].marks) != 3 || students[i].roll < 0 || students[i].marks < 0) return 1;
    file = fopen("students.txt", "w");
    if (file == NULL) { perror("students.txt"); return 1; }
    for (i = 0; i < count; ++i) if (fprintf(file, "%s %d %.2f\n", students[i].name, students[i].roll, students[i].marks) < 0) { fclose(file); return 1; }
    if (fclose(file) != 0) return 1;
    file = fopen("students.txt", "r");
    if (file == NULL) { perror("students.txt"); return 1; }
    while (fscanf(file, "%63s %d %lf", student.name, &student.roll, &student.marks) == 3)
        printf("Name: %s | Roll: %d | Marks: %g\n", student.name, student.roll, student.marks);
    if (ferror(file) || fclose(file) != 0) return 1;
    return 0;
}
