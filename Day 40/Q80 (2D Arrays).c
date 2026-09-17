/* Official question Q80:
Multiply two matrices.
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
    int first[100][100], second[100][100];
    long long result[100][100] = {{0}};
    int rows, inner, columns, r, c, k, second_rows;
    if (scanf("%d %d", &rows, &inner) != 2 || rows < 1 || rows > 100 || inner < 1 || inner > 100) return 1;
    for (r = 0; r < rows; ++r) for (c = 0; c < inner; ++c) if (scanf("%d", &first[r][c]) != 1) return 1;
    if (scanf("%d %d", &second_rows, &columns) != 2 || second_rows != inner || columns < 1 || columns > 100) return 1;
    for (r = 0; r < second_rows; ++r) for (c = 0; c < columns; ++c) if (scanf("%d", &second[r][c]) != 1) return 1;
    for (r = 0; r < rows; ++r) {
        for (c = 0; c < columns; ++c) {
            for (k = 0; k < inner; ++k) {
                long long product, sum;
                if (!checked_mul_ll(first[r][k], second[k][c], &product) ||
                    !checked_add_ll(result[r][c], product, &sum)) return 1;
                result[r][c] = sum;
            }
        }
    }
    for (r = 0; r < rows; ++r) {
        for (c = 0; c < columns; ++c) printf("%s%" LLONG_SPECIFIER "d", c == 0 ? "" : " ", result[r][c]);
        putchar('\n');
    }
    return 0;
}
