/**
 * Assumption:
 * - input file is already well formatted <->
 *   - Not empty
 *   - Matched format: 
 *     - Seed: % DEF_TO_STR(SEED_LEN) s\n
 *     - Password start: %u\n
 *     - Password length: %u\n
 *
 * - With my input, you should get: gvhjrvqpmrhjqpmg
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <math.h>

#define VAL_TO_STR(VAL)	#VAL
#define DEF_TO_STR(DEF)	VAL_TO_STR(DEF)

#define SEED_LEN        8
#define CHALLENGE_ARGS  3

uint32_t computeCopySizeFromLoops(uint32_t n) {
        return ((uint32_t)pow(n, 2) + n) / 2;
}

int main(void) {
        char const * const fName = "../input.txt";
        FILE *fp = NULL;
        int rc = 0;
        char seed[SEED_LEN+1] = { 0 };
        uint32_t psswdStart = 0;
        uint32_t psswdLen   = 0;
        uint32_t arraySize = 0;
        char *chars = NULL;
        char *fillingPtr = NULL, *copyPtr = NULL;
        char *psswdEnd   = NULL;
        double d = 0.;
        uint32_t nLoops = 0;
        uint32_t l = 0, i = 0;
        
        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        rc = fscanf(fp, "Seed: %" DEF_TO_STR(SEED_LEN) "s\n"
                        "Password start: %u\n"
                        "Password length: %u\n",
                    seed, &psswdStart, &psswdLen);

        fclose(fp); /* File ptr not needed after this point, so close it */

        if (CHALLENGE_ARGS != rc) {
                printf("Number of args read is %u, %u were expected...\n",
                       rc, CHALLENGE_ARGS);
                return EXIT_FAILURE;
        }
        printf("Args read are:\n");
        printf("- Seed           : %*s\n", SEED_LEN, seed);
        printf("- Password start : %u\n", psswdStart);
        printf("- Password length: %u\n", psswdLen);

        /* Minimum array size to iterate over with, to build the password */
        arraySize = psswdStart + psswdLen + 1;
        chars = (char *) malloc(arraySize * sizeof(*chars));
        if ( !chars ) {
                printf("Failed to allocate the sequence array...\n");
                return EXIT_FAILURE;
        }
        chars[arraySize-1] = '\0';
        /* Copy seed into sequence array */
        strncpy(chars, seed, SEED_LEN);
        /* Set the copy, filling and end ptrs */
        copyPtr    = chars;
        fillingPtr = chars + SEED_LEN;
        psswdEnd   = chars + arraySize-2;

        /* The sum of N first number is an arithmetic serie where the result
         * can be found in O(1) with the formula: n(n+1)/2 = x
         * Inverting the formula gives the number of loop required to reach a
         * known point.
         * It's a quadratic formula, so we use: (-b +- sqrt(b - 4ac)) / 2a,
         * with the origin formula: n^2 + n - 2x = 0, a = 1, b = 1, c = -2
         * Introduced in the quadratic formula, we get:
         *              (-1 +- sqrt(1 + 8x)) / 2 = n
         * As we're looking for a positive value,
         * we can only compute with the + sign.
         *
         * Here, our starting point will be the password starting position. */
        /* Remove SEED_LEN, as it is the reference and does not intervene in
         * the sum of the n first numbers */
        d = ((-1) + sqrt(1 + 8 * (arraySize - SEED_LEN))) / 2;
        nLoops = (d - (uint32_t)d) != 0.0 ? d+1 : d;
        printf("Number of loops in order to reach our password: %u\n", nLoops);
        printf("Quick check (Lower point): SEED_LEN + (n^2 + n)/2 = %u\n",
               SEED_LEN + computeCopySizeFromLoops(nLoops-1));
        printf("Quick check (Upper point): SEED_LEN + (n^2 + n)/2 = %u\n",
               SEED_LEN + computeCopySizeFromLoops(nLoops));

        for (l = 1; l <= nLoops; l++, copyPtr += l+1) {
                for (i = 0; i < l; i++) {
                        *fillingPtr = *copyPtr;

                        fillingPtr++;
                        copyPtr--;

                        if (fillingPtr == psswdEnd)
                                break;
                }

                /*if (l < 20)
                        printf("%2d: %s\n", l, chars);*/
        }

        printf("Password is: %*.*s\n", psswdLen, psswdLen, fillingPtr - psswdLen);

        return EXIT_SUCCESS;
}
