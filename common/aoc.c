//
// Created by CJ Ward on 11/30/26.
//

#include <stdio.h>
#include "aoc.h"

const char *aoc_status_str(aoc_status_t status) {
    const char *status_str;
    switch (status) {
        case AOC_OK:
            status_str = "AOC_OK";
            break;
        case AOC_FAILED_TO_OPEN_FILE:
            status_str = "AOC_FAILED_TO_OPEN_FILE";
            break;
        case AOC_FAILED_TO_READ_FILE:
            status_str = "AOC_FAILED_TO_READ_FILE";
            break;
        case AOC_FILE_TOO_BIG:
            status_str = "AOC_FILE_TOO_BIG";
            break;
        case AOC_FAILED_TO_CLOSE_FILE:
            status_str = "AOC_FAILED_TO_CLOSE_FILE";
            break;
        case AOC_INVALID_ARGUMENT:
            status_str = "AOC_INVALID_ARGUMENT";
            break;
        case AOC_TOO_MANY_LINES:
            status_str = "AOC_TOO_MANY_LINES";
            break;
        case AOC_UNEXPECTED_INPUT:
            status_str = "AOC_UNEXPECTED_INPUT";
            break;
        case AOC_NUMBER_TOO_LARGE:
            status_str = "AOC_NUMBER_TOO_LARGE";
            break;
        default:
            status_str = "UNKNOWN";
            break;
    }
    return status_str;
}

aoc_status_t aoc_read_file(const char *path, char *buf, size_t buf_cap, size_t *out_len) {
    aoc_status_t status = AOC_OK;

    if ((path == NULL) || (buf == NULL) || (buf_cap == 0U) || (out_len == NULL)) {
        status = AOC_INVALID_ARGUMENT;
    }

    size_t count = 0;
    FILE *fptr = NULL;

    if (status == AOC_OK) {
        *out_len = 0;
        fptr = fopen(path, "rb");
        if (fptr == NULL) {
            status = AOC_FAILED_TO_OPEN_FILE;
        }
    }

    if (status == AOC_OK) {
        count = fread(buf, 1U, buf_cap - 1, fptr);

        if (ferror(fptr) != 0) {
            status = AOC_FAILED_TO_READ_FILE;
        }
    }

    if (status == AOC_OK) {
        if (count == buf_cap - 1) {
            int next = fgetc(fptr);
            if (next != EOF) {
                status = AOC_FILE_TOO_BIG;
            }
        }
    }

    if (status == AOC_OK) {
        buf[count] = '\0';
    }

    if (fptr != NULL) {
        int close_status = fclose(fptr);
        if ((close_status != 0) && (status == AOC_OK)) {
            status = AOC_FAILED_TO_CLOSE_FILE;
        }
    }

    if (status == AOC_OK) {
        *out_len = count;
    }

    return status;
}

aoc_status_t aoc_split_lines(char *s, size_t s_len, char *lines[], size_t lines_cap, size_t *out_len) {
    aoc_status_t status = AOC_OK;

    if ((s == NULL) || (lines == NULL) || (out_len == NULL)) {
        status = AOC_INVALID_ARGUMENT;
    }

    if (status == AOC_OK) {
        *out_len = 0U;
        size_t count = 0U;
        char *line_start = &s[0];

        for (size_t i = 0U; (i <= s_len) && (status == AOC_OK); i++) {
            if ((s[i] == '\n') || (s[i] == '\0')) {
                if (line_start != &s[s_len]) {
                    if (count >= lines_cap) {
                        status = AOC_TOO_MANY_LINES;
                        count = 0U;
                    } else {
                        s[i] = '\0';
                        lines[count] = line_start;
                        count++;
                        line_start = &s[i + 1];
                    }
                }
            }
        }
        *out_len = count;
    }
    return status;
}