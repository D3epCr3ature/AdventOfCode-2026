/**
 * Assumption:
 * - input file is already well formatted <->
 *   - No other characters than "roygbv"
 *   - No dups in pattern
 *   - Not empty
 *
 * - With my input, you should get: 5683 (for readability: 5'683)
 */
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#define PATTERN "roygbv"
#define PATTERN_LEN (sizeof(PATTERN) - 1)
#define STARTING_WAYPOINT 'r'

typedef struct {
        int c;
        uint8_t idx;
} map;

int main(void) {
        char const * const fName = "../input.txt";
        FILE *fp = NULL;
        char *ptr = PATTERN;
        int c = 0;
        uint32_t i = 0, acc = 0;
        uint32_t repetitions[PATTERN_LEN] = { 0 };
        map indexes[PATTERN_LEN] = { 0 };
        uint32_t noRepCnt = 0;

        /* Set pointer to starting waypoint */
        for (i = 0; i < PATTERN_LEN; i++) {
                if (*ptr == STARTING_WAYPOINT)
                        break;
                
                ptr++;
        }
        printf("Starting waypoint is: '%c'\n", *ptr);

        /* *** Fill up indexes *** */
        /* Note: The starting point is always the furthest value
         *       (loop through pattern to reach it) */
        for (i = 0; i < PATTERN_LEN; i++) {
                indexes[i].c = *ptr;
                indexes[i].idx = i;

                /* Check if ptr is at the beginning and loop to the end */
                if (ptr == (char *)PATTERN) {
                        /* No need for "-1", as ptr is decrease afterwards */
                        ptr = PATTERN + PATTERN_LEN;
                }

                /* Decrease ptr in PATTERN */
                ptr--;
        }

        printf("Here's the optimal order:\n");
        for (i = 0; i < PATTERN_LEN; i++) {
                printf("- key[%c]: idx[%u]\n", indexes[i].c, indexes[i].idx);
        }

        /* *** Open file *** */
        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        /* *** File reading *** */
        /* Count each letter of pattern stored in reversed order */
        c = fgetc(fp);
        while ((c != '\n') && (c != EOF)) {
                for (i = 0; i < PATTERN_LEN; i++) {
                        if (c == indexes[i].c) {
                                repetitions[indexes[i].idx]++;
                                break;
                        }
                }

                c = fgetc(fp);
        }

        printf("Here's the counting result:\n");
        for (i = 0; i < PATTERN_LEN; i++) {
                printf("- %c: Counted %u\n", indexes[i].c,
                                             repetitions[indexes[i].idx]);
        }

        fclose(fp);

        /* *** Compute result *** */
        /* Isolate starting waypoint treatment, as the first index has not 
         * the following instruction: 
         * acc += PATTERN_LEN - noRepCnt - 1; */
        if (repetitions[indexes[0].idx] == 0) {
                noRepCnt = 1;
        } else {
                acc = repetitions[indexes[0].idx] * PATTERN_LEN;
        }

        for (i = 1; i < PATTERN_LEN; i++) {
                if (repetitions[indexes[i].idx] == 0) {
                        noRepCnt++;
                } else {
                        acc += (repetitions[indexes[i].idx] - 1) * PATTERN_LEN;
                        acc += PATTERN_LEN - noRepCnt - 1;

                        noRepCnt = 0; /* Reset counter, as it is not empty */
                }
        }

        printf("Starting at '%c', the program lead to a value of: %u\n",
               STARTING_WAYPOINT, acc);

        return EXIT_SUCCESS;
}
