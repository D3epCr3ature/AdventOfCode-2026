/**
 * Assumption:
 * - input file is already well formatted <->
 *   - ..
 *   - Not empty
 *
 * - ..
 *
 * - With my input, you should get: ... (for readability: ...)
 */
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

int main(void) {
        char const * const fName = "../input.txt";
        FILE *fp = NULL;
        
        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        /* ... */

        fclose(fp); /* File ptr not needed after this point, so close it */

        /* ... */

        return EXIT_SUCCESS;
}
