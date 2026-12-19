/**
 * Assumption:
 * - input file is already well formatted <->
 *   - Each line has the same length
 *   - Not empty
 *
 * - With my input, you should get: 1119 
 */
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#define TREE_SYMBOL '#'

typedef struct {
        uint32_t w; /* Width */
        uint32_t h; /* Height */
        char **m;   /* Map of the */
} map;

/* Return the number of columns, without the '\n' */
uint32_t getWidth(FILE* fp) {
        uint32_t i = 0;
        int c = 0;

        rewind(fp);

        do {
                c = fgetc(fp);
                i++;
        } while (c != '\n');

        return i-1;
}

uint32_t getHeightFromWidth(FILE* fp, uint32_t w) {
        int32_t fSize = 0;

        fseek(fp, 0, SEEK_END);

        fSize = ftell(fp);

        return fSize / (w+1);
}

char **allocateMap(uint32_t w, uint32_t h) {
        char **m = NULL;
        uint32_t i = 0;

        m = (char **) malloc(h * sizeof(char *));
        if ( !m ) {
                printf("Allocating rows failed...\n");
                return m;
        }

        for (i = 0; i < h; i++) {
                m[i] = (char *) malloc(w * sizeof(char));
                if ( !m[i] ) {
                        printf("Allocating columns failed...\n");
                        for ( ; i > 0; i--) {
                                free(m[i-1]);
                        }
                        free(m);
                        return NULL;
                }
        }

        return m;
}

void fillMapFromFile(FILE *fp, map *mp) {
        uint32_t i = 0, j = 0;

        rewind(fp);

        for (i = 0; i < mp->h; i++) {
                for (j = 0; j < mp->w; j++) {
                        mp->m[i][j] = fgetc(fp);
                }
                /* Skip '\n' */
                (void) fgetc(fp);
        }
}

void printMap(map *mp) {
        uint32_t i = 0, j = 0;
        printf("Map of size: %ux%u\n", mp->w, mp->h);
        for (i = 0; i < mp->h; i++) {
                for (j = 0; j < mp->w; j++) {
                        printf("%c ", mp->m[i][j]);
                }
                printf("\n");
        }
        printf("Map of size: %ux%u\n", mp->w, mp->h);
}

uint32_t countSquares(map *mp) {
        uint32_t i = 0, j = 0, k = 0, l = 0;
        uint32_t maxSquareHeight = 0;
        uint32_t maxSquareWidth  = 0;
        uint32_t maxSize = 0;
        uint32_t counter = 0;

        for (i = 0; i < mp->h; i++) {
                /* Determine max square possible height */
                maxSquareHeight = mp->h - i;

                for (j = 0; j < mp->w; j++) {
                        /* Determine max square possible width */
                        maxSquareWidth = mp->w - j;
                        
                        /* As it's a square, max size is the minimum
                         * between width and height */
                        maxSize = maxSquareHeight < maxSquareWidth ?
                                  maxSquareHeight : maxSquareWidth;

                        /* Check every possible size from position */
                        for (k = 1; k < maxSize; k++) {
                                //printf("Size[%u]\n", k);
                                /* Count squares and its rotations */
                                for (l = 0; l < k; l++) { 
                                        //printf("  - Rotation[%u]\n", l);
                                        //printf("  - m[%d][%d]\n", i    , j  +l);
                                        //printf("  - m[%d][%d]\n", i  +l, j+k  );
                                        //printf("  - m[%d][%d]\n", i+k-l, j    );
                                        //printf("  - m[%d][%d]\n", i+k  , j+k-l);
                                        if ((mp->m[i    ][j  +l] == TREE_SYMBOL) &&
                                            (mp->m[i  +l][j+k  ] == TREE_SYMBOL) &&
                                            (mp->m[i+k-l][j    ] == TREE_SYMBOL) &&
                                            (mp->m[i+k  ][j+k-l] == TREE_SYMBOL)) {
                                            counter++;
                                    }
                                }
                        }
                }
        }

        return counter;
}

void freeMap(char **m, uint32_t h) {
        uint32_t i = 0;

        for (i = 0; i < h; i++)
                free(m[i]);

        free(m);
}

int main(void) {
        char const * const fName = "../input.txt";
        FILE *fp = NULL;
        map mp = { 0, 0, NULL };
        uint32_t squares = 0;

        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        mp.w = getWidth(fp);
        mp.h = getHeightFromWidth(fp, mp.w);

        mp.m = allocateMap(mp.w, mp.h);

        fillMapFromFile(fp, &mp);
        fclose(fp); /* File no longer required after this point */

        printMap(&mp);

        squares = countSquares(&mp);

        printf("In this map, there is %u squares of trees ('%c')!\n",
               squares, TREE_SYMBOL);

        freeMap(mp.m, mp.h);

        return EXIT_SUCCESS;
}
