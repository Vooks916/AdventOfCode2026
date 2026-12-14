//
// Created by CJ Ward on 11/30/26.
//

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include "aoc.h"

#define INPUT_CAP 8192U
#define LINES_CAP 2048U
#define MAX_ID 1000U
#define NUM_MAX_VALUES 3U

aoc_status_t part_1(char *lines[], size_t num_lines, uint64_t *part_1_answer) {
    aoc_status_t status = AOC_OK;
    static uint16_t id_count[MAX_ID];
    static uint16_t max_counts[NUM_MAX_VALUES];
    char *end = NULL;

    for (size_t i = 0U; i < num_lines && status == AOC_OK; i++) {
        errno = 0;
        unsigned long value = strtoul(lines[i], &end, 10);

        if (end == lines[i] || *end != '\0') {
            status = AOC_UNEXPECTED_INPUT;
        } else if (errno == ERANGE || value > UINT16_MAX) {
            status = AOC_NUMBER_TOO_LARGE;
        } else {
            uint16_t id = (uint16_t)value;
            id_count[id] = id_count[id] + 1U;
        }
    }

    // Arg I couldn't logic out making this work in the for loop above :(
    for (uint16_t i = 0U; i < MAX_ID; i++) {
        for (uint16_t j = 0U; j < NUM_MAX_VALUES; j++) {
            if (id_count[i] > id_count[max_counts[j]]) {
                for (uint16_t k = NUM_MAX_VALUES - 1U; k > j; k--) {
                    max_counts[k] = max_counts[k - 1U];
                }
                max_counts[j] = i;
                break;
            }
        }
    }

    if (status == AOC_OK) {
        *part_1_answer = max_counts[0] * max_counts[1] * max_counts[2];
    }

    return status;
}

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

        if (status != AOC_OK) {
            (void)fprintf(stderr, "Error reading file: %s\n", aoc_status_str(status));
        }
    }

    if (status == AOC_OK) {
        status = aoc_split_lines(input, input_length, lines, lines_cap, &num_lines);

        if (status != AOC_OK) {
            (void)fprintf(stderr, "Error splitting input to lines: %s\n", aoc_status_str(status));
        }
    }

    // Part 1
    if (status == AOC_OK) {
        uint64_t part_1_answer = 0U;
        status = part_1(lines, num_lines, &part_1_answer);

        if (status == AOC_OK) {
            (void)printf("Part 1: %" PRIu64 "\n", part_1_answer);
        } else {
            (void)fprintf(stderr, "Error computing Part 1: %s\n", aoc_status_str(status));
        }
    }

    if (status != AOC_OK) {
        exit_code = EXIT_FAILURE;
    }

    return exit_code;
}
