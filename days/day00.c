//
// Created by CJ Ward on 11/30/26.
//

#include <stdio.h>
#include <stdlib.h>
#include "aoc.h"

#define INPUT_CAP 8192U
#define LINES_CAP 2048U

int main(int argc, char *argv[]) {
    int exit_code = EXIT_SUCCESS;
    aoc_status_t status = AOC_OK;
    static char input[INPUT_CAP];
    static char *lines[LINES_CAP];
    size_t input_cap = sizeof(input);
    size_t lines_cap = sizeof(lines) / sizeof(lines[0]);
    size_t input_length = 0U;
    size_t num_lines = 0U;

    if (argc != 2) {
        status = AOC_INVALID_ARGUMENT;
        (void)fprintf(stderr, "Please provide one argument, the filepath to the input\n");
    }

    if (status == AOC_OK) {
        status = aoc_read_file(argv[1], input, input_cap, &input_length);

        if (status == AOC_OK) {
            (void)printf("Read %zu bytes from %s.\n", input_length, argv[1]);
        } else {
            (void)fprintf(stderr, "Error reading file: %s\n", aoc_status_str(status));
        }
    }

    if (status == AOC_OK) {
        status = aoc_split_lines(input, input_length, lines, lines_cap, &num_lines);

        if (status == AOC_OK) {
            (void)printf("Split input into %zu lines\n", num_lines);
            for (size_t i = 0U; i < num_lines; i++) {
                (void)printf("%s\n", lines[i]);
            }
        } else {
            (void)fprintf(stderr, "Error splitting input to lines: %s\n", aoc_status_str(status));
        }
    }

    if (status != AOC_OK) {
        exit_code = EXIT_FAILURE;
    }

    return exit_code;
}
