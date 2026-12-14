//
// Created by CJ Ward on 11/30/26.
//

#ifndef AOC2026_AOC_H
#define AOC2026_AOC_H

#include <stddef.h>

typedef enum {
    AOC_OK = 0,
    AOC_FAILED_TO_OPEN_FILE,
    AOC_FAILED_TO_READ_FILE,
    AOC_FILE_TOO_BIG,
    AOC_FAILED_TO_CLOSE_FILE,
    AOC_INVALID_ARGUMENT,
    AOC_TOO_MANY_LINES,
    AOC_UNEXPECTED_INPUT,
    AOC_NUMBER_TOO_LARGE
} aoc_status_t;

// Returns a printable name for status. Never returns NULL
const char *aoc_status_str(aoc_status_t status);

/* Reads an input file from the given filepath and places it into buf.
 * buf is always NUL-terminated on success.
 * out_len excludes the `\0` and will hold 0 on failure.
 * The most this can read is buf_cap - 1 bytes.
 * AOC_FILE_TOO_BIG is returned when a file has buf_cap bytes or more.
 * The contents of buf are unspecified on failure. A failed read may leave it partially-written
 * and without a terminator.
 */
aoc_status_t aoc_read_file(const char *path, char *buf, size_t buf_cap, size_t *out_len);

/* Replaces each '\n' with '\0' and collects pointers to the start of each line in an array
 * s[s_len] must be '\0'
 * An empty string will return AOC_OK with *out_len = 0
 * s is modified in place
 * out_len will hold 0 on failure
 * The contents of lines and s are unspecified on failure. A failed split may leave lines partially-written and s with
 * only some '\n' replaced with '\0'
 */
aoc_status_t aoc_split_lines(char *s, size_t s_len, char *lines[], size_t lines_cap, size_t *out_len);

#endif //AOC2026_AOC_H
