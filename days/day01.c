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
#define MAX_ID 999U
#define NUM_TOP_IDS 3U
#define NUM_BOTTOM_IDS 3U

static aoc_status_t part_1(char *lines[], size_t num_lines, uint64_t *part_1_answer) {
    aoc_status_t status = AOC_OK;
    static uint16_t id_count[MAX_ID + 1U];
    static uint16_t top_ids[NUM_TOP_IDS]; // ID 0 doubles as "empty slot". It should not show up in the dataset
    char *end = NULL;

    for (size_t i = 0U; (i < num_lines) && (status == AOC_OK); i++) {
        errno = 0;
        unsigned long value = strtoul(lines[i], &end, 10);

        if ((end == lines[i]) || (*end != '\0')) {
            status = AOC_UNEXPECTED_INPUT;
        } else if ((errno == ERANGE) || (value > MAX_ID)) {
            status = AOC_NUMBER_TOO_LARGE;
        } else {
            uint16_t id = (uint16_t)value;
            id_count[id] = id_count[id] + 1U;
        }
    }

    // Arg I couldn't logic out making this work in the for loop above :(
    if (status == AOC_OK) {
        for (uint16_t i = 0U; i <= MAX_ID; i++) {
            for (uint16_t j = 0U; j < NUM_TOP_IDS; j++) {
                if (id_count[i] > id_count[top_ids[j]]) {
                    for (uint16_t k = NUM_TOP_IDS - 1U; k > j; k--) {
                        top_ids[k] = top_ids[k - 1U];
                    }
                    top_ids[j] = i;
                    break;
                }
            }
        }
    }

    if (status == AOC_OK) {
        *part_1_answer = (uint64_t)top_ids[0] * (uint64_t)top_ids[1] * (uint64_t)top_ids[2];
    }

    return status;
}

static aoc_status_t part_2(char *lines[], size_t num_lines, uint64_t *part_1_answer) {
    aoc_status_t status = AOC_OK;
    static uint16_t id_count[MAX_ID + 1U];
    static uint16_t bottom_ids[NUM_BOTTOM_IDS]; // ID 0 doubles as "empty slot". It should not show up in the dataset
    char *end = NULL;

    for (size_t i = 0U; (i < num_lines) && (status == AOC_OK); i++) {
        errno = 0;
        unsigned long value = strtoul(lines[i], &end, 10);

        if ((end == lines[i]) || (*end != '\0')) {
            status = AOC_UNEXPECTED_INPUT;
        } else if ((errno == ERANGE) || (value > MAX_ID)) {
            status = AOC_NUMBER_TOO_LARGE;
        } else {
            uint16_t id = (uint16_t)value;
            id_count[id] = id_count[id] + 1U;
        }
    }

    // Arg I couldn't logic out making this work in the for loop above :(
    if (status == AOC_OK) {
        for (uint16_t i = 0U; i <= MAX_ID; i++) {
            for (uint16_t j = 0U; j < NUM_BOTTOM_IDS; j++) {
                if (((id_count[i] < id_count[bottom_ids[j]]) || (id_count[bottom_ids[j]] == 0U)) && (id_count[i] != 0U)) {
                    for (uint16_t k = NUM_BOTTOM_IDS - 1U; k > j; k--) {
                        bottom_ids[k] = bottom_ids[k - 1U];
                    }
                    bottom_ids[j] = i;
                    break;
                }
            }
        }
    }

    if (status == AOC_OK) {
        *part_1_answer = (uint64_t)bottom_ids[0] * (uint64_t)bottom_ids[1] * (uint64_t)bottom_ids[2];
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

    // Part 2
    if (status == AOC_OK) {
        uint64_t part_2_answer = 0U;
        status = part_2(lines, num_lines, &part_2_answer);

        if (status == AOC_OK) {
            (void)printf("Part 2: %" PRIu64 "\n", part_2_answer);
        } else {
            (void)fprintf(stderr, "Error computing Part 2: %s\n", aoc_status_str(status));
        }
    }

    if (status != AOC_OK) {
        exit_code = EXIT_FAILURE;
    }

    return exit_code;
}
