//
// Created by CJ Ward on 12/15/26.
//

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "aoc.h"

#define INPUT_CAP 1024U
#define LINES_CAP 1U
#define NUM_COLORS 6U

static aoc_status_t get_value(char c, uint8_t *val) {
    aoc_status_t status = AOC_OK;

    if (val == NULL) {
        status = AOC_INVALID_ARGUMENT;
    }

    if (status == AOC_OK) {
        // Color order given in the problem is r, o, y, g, b, v.
        switch (c) {
            case 'r':
                *val = 0U;
                break;
            case 'o':
                *val = 1U;
                break;
            case 'y':
                *val = 2U;
                break;
            case 'g':
                *val = 3U;
                break;
            case 'b':
                *val = 4U;
                break;
            case 'v':
                *val = 5U;
                break;
            default:
                status = AOC_UNEXPECTED_INPUT;
                break;
        }
    }

    return status;
}

static aoc_status_t get_distance(char from, char to, uint8_t *dist) {
    aoc_status_t status = AOC_OK;
    uint8_t from_val = 0U;
    uint8_t to_val = 0U;

    if (dist == NULL) {
        status = AOC_INVALID_ARGUMENT;
    }

    if (status == AOC_OK) {
        status = get_value(from, &from_val);
    }

    if (status == AOC_OK) {
        status = get_value(to, &to_val);
    }

    if (status == AOC_OK) {
        const uint8_t cycle_dist = NUM_COLORS;
        *dist = ((to_val + cycle_dist - from_val) % cycle_dist);

        if (*dist == 0U) {
            // To and From are the same char, so it has to travel the full cycle to reach the next one
            *dist = cycle_dist;
        }
    }

    return status;
}

static aoc_status_t part_1(char const *input, uint16_t *total_dist) {
    aoc_status_t status = AOC_OK;

    if ((input == NULL) || (total_dist == NULL)) {
        status = AOC_INVALID_ARGUMENT;
    }

    if (status == AOC_OK) {
        char from = 'r';
        *total_dist = 0U;

        for (size_t i = 0U; (i < INPUT_CAP) && (input[i] != '\0') && (status == AOC_OK); i++) {
            uint8_t dist = 0U;
            status = get_distance(from, input[i], &dist);

            if (status == AOC_OK) {
                *total_dist += dist;
                from = input[i];
            }
        }
    }

    return status;
}

// count is zeroed by the caller
static aoc_status_t count_input(char const *input, uint16_t count[NUM_COLORS]) {
    aoc_status_t status = AOC_OK;

    if ((input == NULL) || (count == NULL)) {
        status = AOC_INVALID_ARGUMENT;
    }

    if (status == AOC_OK) {
        for (size_t i = 0U; (i < INPUT_CAP) && (input[i] != '\0') && (status == AOC_OK); i++) {
            uint8_t val = 0U;
            status = get_value(input[i], &val);

            if (status == AOC_OK) {
                count[val]++;
            }
        }
    }

    return status;
}

static aoc_status_t part_2(char const *input, uint16_t *total_dist) {
    aoc_status_t status = AOC_OK;
    uint16_t count[NUM_COLORS] = {0U};

    if ((input == NULL) || (total_dist == NULL)) {
        status = AOC_INVALID_ARGUMENT;
    }

    if (status == AOC_OK) {
        status = count_input(input, count);
    }

    if (status == AOC_OK) {
        *total_dist = 0U;

        for (uint8_t i = 0U; i < NUM_COLORS; i++) {
            if (i == 0U) {
                // We start at 'r', so we don't have to worry about any transition cases to it
                *total_dist += (uint16_t)(count[i] * NUM_COLORS);
            } else if (count[i] == 0U) {
                // Remove one due to inefficient transition if one can happen
                // We stop before j == 0 because it will never be possible/efficient to transition back to red
                bool transition_can_happen = false;
                for (uint8_t j = (uint8_t)(i - 1U); (j > 0U) && (!transition_can_happen); j--) {
                    if (count[j] != 0U) {
                        transition_can_happen = true;
                    }
                }

                if (transition_can_happen) {
                    *total_dist -= 1U;
                }
            } else {
                // Add 6 for every instance of the letter aside from one, which only gets 5 (the max transition to it)
                // If the transition is less than 5 in reality, it will be accounted for in the branch above
                *total_dist += (uint16_t)(((count[i] - 1U) * NUM_COLORS) + NUM_COLORS - 1U);
            }
        }
    }

    return status;
}

int main(int argc, char *argv[]) {
    int exit_code = EXIT_SUCCESS;
    aoc_status_t status = AOC_OK;
    static char input[INPUT_CAP];
    static char *lines[LINES_CAP];
    size_t input_cap = sizeof(input);
    size_t num_lines = 0U;
    size_t input_length = 0U;
    uint16_t total_dist = 0U;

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
        status = aoc_split_lines(input, input_length, lines, LINES_CAP, &num_lines);

        if (status != AOC_OK) {
            (void)fprintf(stderr, "Error splitting input to lines: %s\n", aoc_status_str(status));
        } else if (num_lines == 0U) {
            status = AOC_UNEXPECTED_INPUT;
            (void)fprintf(stderr, "Input must have one line: %s\n", aoc_status_str(status));
        } else {
            /* Input is valid */
        }
    }

    if (status == AOC_OK) {
        status = part_1(lines[0], &total_dist);

        if (status == AOC_OK) {
            (void)printf("Part 1: %" PRIu16 "\n", total_dist);
        } else {
            (void)fprintf(stderr, "Error computing Part 1: %s\n", aoc_status_str(status));
        }
    }

    if (status == AOC_OK) {
        status = part_2(lines[0], &total_dist);

        if (status == AOC_OK) {
            (void)printf("Part 2: %" PRIu16 "\n", total_dist);
        } else {
            (void)fprintf(stderr, "Error computing Part 2: %s\n", aoc_status_str(status));
        }
    }

    if (status != AOC_OK) {
        exit_code = EXIT_FAILURE;
    }

    return exit_code;
}
