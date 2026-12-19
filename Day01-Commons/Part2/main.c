/**
 * Assumption:
 * - input file is already well formatted <->
 *   - One number per line
 *   - Not empty
 *
 * - X least common numbers have unique repetitions
 *   - From testing, even if it does, it doesn't matter in the end
 *     It works as well!
 *
 * - With my input, you should get: 388672872 (for readability: 388'672'872)
 */
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#define X_LEAST_COMMON          3
/* From Day01 challenge, my highest repetition was 7.
 * So let's use it to set an array of repetitions,
 * in order to find the least common ones this time. */
#define HIGHEST_REP_IN_DAY01    7

typedef struct {
        uint32_t n;
        uint32_t repetitions;
} data;

uint32_t countNewline(FILE *fp) {
        uint32_t res = 0;
        int c = '\0';

        if ( !fp ) {
                printf("Invalid fp...\n");
                return 0;
        }

        rewind(fp); /* Restart at the beginning of the file ptr */

        do {
                c = getc(fp);
                if (c == '\n')
                        res++;
        } while (c != EOF);

        return res;
}

data *readStoreAndCountNumbers(FILE *fp, uint32_t elems, uint32_t *nDatas) {
        uint32_t i = 0, j = 0;
        data d = {0, 0};
        uint32_t storedDatas = 0;
        /* Worst case, every line is a unique number */
        data *datas = (data *)calloc(elems, sizeof(data));
        if ( !datas ) {
                printf("Failed to allocate the array of datas.\n");
                return datas;
        }

        rewind(fp); /* Restart at the beginning of the file ptr */

        for (i = 0; i < elems; i++) {
                /* Assume that fscanf never fails, in order to ease logic */
                /* WARNING: Very bad habit to not check the return value! */
                fscanf(fp, "%u\n", &d.n);

                /* Is it already stored? */
                for (j = 0; j < storedDatas; j++) {
                        /* If yes, increase repetitions counter */
                        if (datas[j].n == d.n) {
                                datas[j].repetitions++;
                                break;
                        }
                }

                /* If j == storedDatas, then datas not stored yet, so do it */
                if (j == storedDatas) {
                        datas[j].n = d.n;
                        datas[j].repetitions = 1;

                        storedDatas++;
                }
        }

        *nDatas = storedDatas;
        return datas;
}

data *findLeastCommons(data *datas, uint32_t elems) {
        uint32_t i = 0, j = 0, k = 0;
        data *commons = (data *)calloc(X_LEAST_COMMON, sizeof(*datas));
        if ( !commons ) {
                printf("Failed to allocate the array of most common datas.\n");
                return commons;
        }

        /* Set the highest repetition from DAY01, as baseline */
        for (i = 0; i < X_LEAST_COMMON; i++)
                commons[i].repetitions = HIGHEST_REP_IN_DAY01;

        /* For all elements, find if it's in the X most common ones */
        for (i = 0; i < elems; i++) {
                for (j = 0; j < X_LEAST_COMMON; j++) {
                        /* Is the current repetition higher than one stored? */
                        if (datas[i].repetitions < commons[j].repetitions) {
                                /* Yes, then shift existing numbers */
                                for (k = X_LEAST_COMMON-1; k > j; k--) {
                                        commons[k].n = commons[k-1].n;
                                        commons[k].repetitions = commons[k-1].repetitions;
                                }

                                /* Overwrite number */
                                commons[j].n = datas[i].n;
                                commons[j].repetitions = datas[i].repetitions;

                                break;
                        }

                        /* Else, go to the next element */
                }
        }

        return commons;
}

int main(void) {
        char const * const fName = "input.txt";
        FILE *fp = NULL;
        uint32_t newlines = 0;
        data *datas = NULL;
        uint32_t i = 0, storedDatas = 0;
        data *commons = NULL;
        uint32_t multRes = 1;
        
        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        newlines = countNewline(fp);
        printf("There are %u elements in the %s file.\n", newlines, fName);

        datas = readStoreAndCountNumbers(fp, newlines, &storedDatas);
        if ( !datas ) {
                printf("Error during readStoreAndCountNumbers...\n");
                fclose(fp);
                return EXIT_FAILURE;
        }

        fclose(fp); /* File ptr not needed after this point, so close it */

        /* Quick preview on the reading part */
        printf("There are %u stored datas.\n", storedDatas);
        #if 0
        printf("Here's all of the read datas:\n");
        for (i; i < storedDatas; i++) {
        #else
        printf("Here's a preview of read datas:\n");
        for (i = 0; i < 12; i++) {
        #endif
                printf("- %u: Counted %u times\n", datas[i].n,         \
                                                   datas[i].repetitions);
        }

        commons = findLeastCommons(datas, storedDatas);
        if ( !commons ) {
                printf("Error during mostCommons...\n");
                free(datas);
                return EXIT_FAILURE;
        }
        printf("Here's the %d least common numbers:\n", X_LEAST_COMMON);
        for (i = 0; i < X_LEAST_COMMON; i++) {
                printf("- %u: Counted %u times\n", commons[i].n,         \
                                                   commons[i].repetitions);

                /* Avoid too much loop by computing the result here */
                multRes *= commons[i].n;
        }
        
        printf("Here's the multiplication result of those numbers: %u\n",
               multRes);

        free(commons);
        free(datas);

        return EXIT_SUCCESS;
}
