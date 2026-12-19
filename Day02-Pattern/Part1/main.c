/**
 * Assumption:
 * - input file is already well formatted <->
 *   - No other characters than "roygbv"
 *   - Not empty
 *
 * - With my input, you should get: 3544 (for readability: 3'544)
 */
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#define PATTERN "roygbv"
#define PATTERN_LEN (sizeof(PATTERN) - 1)
#define STARTING_WAYPOINT 'r'

int main(void) {
        char const * const fName = "../input.txt";
        FILE *fp = NULL;
        char *ptr = PATTERN;
        int c = 0;
        uint32_t i = 0, acc = 0;

        /* Set pointer to starting waypoint */
        for (i = 0; i < PATTERN_LEN; i++) {
                if (*ptr == STARTING_WAYPOINT)
                        break;
                
                ptr++;
        }
        printf("Starting waypoint is: '%c'\n", *ptr);

        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        c = fgetc(fp);
        while ((c != '\n') && (c != EOF)) {
                for (i = 0; i < PATTERN_LEN; i++) {
                        /* Increase accumulator and position
                         * (and loop it if end of pattern reached) */
                        acc++;
                        ptr++;
                        if (*ptr == '\0') {
                                ptr = PATTERN;
                        }

                        /* Test if position reached, based on read input */
                        if (*ptr == c)
                                break;
                }

                /* Read the next position */
                c = fgetc(fp);
        }

        printf("Starting at '%c', the program lead to a value of: %u\n",
               STARTING_WAYPOINT, acc);

        fclose(fp);

        return EXIT_SUCCESS;
}
