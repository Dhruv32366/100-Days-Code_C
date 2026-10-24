/* Official question Q127:
Write a program that reads text from input.txt, converts all lowercase letters to uppercase, and writes the result to output.txt.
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
    FILE *input = fopen("input.txt", "r");
    FILE *output;
    int character;
    if (input == NULL) { perror("input.txt"); return 1; }
    output = fopen("output.txt", "w");
    if (output == NULL) { perror("output.txt"); fclose(input); return 1; }
    while ((character = fgetc(input)) != EOF) if (fputc(toupper((unsigned char)character), output) == EOF) { fclose(input); fclose(output); return 1; }
    if (ferror(input) || fclose(input) != 0 || fclose(output) != 0) return 1;
    return 0;
}
