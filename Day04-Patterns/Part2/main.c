/**
 * Assumption:
 * - input file is already well formatted <->
 *   - One sequence per line
 *   - Not empty
 *
 * Major changes:
 * - All "uint8_t" -> "uint16_t"
 * - MAX_LINE_LEN updated to 20'000
 * - MAX_LINES    updated to      1
 *
 * Note(s):
 * For optimization and ease memory management, I first ran the program to find
 * the numbers of lines and the longest line length.
 * The output was:
 * - 1 lines
 * - longest line is 20000 characters long
 *
 * - With my input, you should get: 1921
 */
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#define MAX_LINE_LEN    20000
#define STRING_LEN      ((MAX_LINE_LEN) + 1)

#define MAX_LINES       1

#define EMPTY_CHAR      '?'
#define POSSIBILITIES   6
const char EXISTING_POSSIBILITIES[POSSIBILITIES] = { 'r', 'o', 'y',
                                                     'g', 'b', 'v' };
typedef struct {
        char str[STRING_LEN];
        uint16_t len;
} pattern;

typedef struct {
        char c;
        uint16_t idx;
} map;

uint32_t countNewlineAndMaxLineWidth(FILE *fp, uint32_t *maxLineLen) {
        uint32_t newlines   = 0;
        uint32_t lineLenMax = 0, lineLen = 0;
        int c = '\0';

        if ( !fp ) {
                printf("Invalid fp...\n");
                return 0;
        }

        rewind(fp); /* Restart at the beginning of the file ptr */

        do {
                c = getc(fp);

                lineLen++;

                if (c == '\n') {
                        newlines++;

                        lineLen--;
                        if (lineLen > lineLenMax)
                                lineLenMax = lineLen;

                        lineLen = 0;
                }
        } while (c != EOF);

        *maxLineLen = lineLenMax;
        return newlines;
}

void readLines(FILE *fp, pattern *lines, uint32_t nLines) {
        int c = 0;
        uint32_t currentLine = 0;
        uint16_t lineLen = 0;

        rewind(fp); /* Restart at the beginning of the file ptr */

        do {
                c = getc(fp);

                if (c == '\n') {
                        /* Cleanly end string */
                        lines[currentLine].str[lineLen] = '\0';
                        /* Set line's length */
                        lines[currentLine].len = lineLen;

                        currentLine++;
                        lineLen = 0;
                } else {
                        lines[currentLine].str[lineLen] = c;
                        lineLen++;
                }
        } while (currentLine < nLines);
}

/* UN-NECESSARY (As I wanted to initially) */
bool isLineEmptyOrWithOnly1KnownChar(const char *str, uint16_t lineLen) {
        uint16_t i = 0;
        char c = '\0';

        for (i = 0; i < lineLen; i++)
                if (str[i] != EMPTY_CHAR)
                        break;

        /* Line is empty */
        if (i == lineLen)
                return true;

        for (/* Keep idx to current value */; i < lineLen; i++) {
                if ( c ) {
                        if (str[i] != EMPTY_CHAR && str[i] != c)
                                return false;
                } else {
                        /* First time 'c' set */
                        c = str[i];
                }
        }

        return true;
}

uint16_t TEMP(const char *str, uint16_t lineLen, pattern *matchingPattern) {
        uint16_t i = 0, j = 0, len = 0;
        map chars[MAX_LINE_LEN] = { };
        uint16_t charsFilled     = 0;
        uint16_t cIdxes[MAX_LINE_LEN] = { };
        bool idxAlreadyStored = false;

        /* From string, filled existing char with their respective index */
        for (i = 0; i < lineLen; i++) {
                if (str[i] != EMPTY_CHAR) {
                        chars[charsFilled].c = str[i];
                        chars[charsFilled].idx = i;
                        charsFilled++;
                }
        }

        /* If the length during filling is 0
         * -> the string contains only empty character */
        if (charsFilled == 0) {
                matchingPattern->str[0] = EXISTING_POSSIBILITIES[0];
                matchingPattern->str[1] = '\0';
                return (matchingPattern->len = 1, matchingPattern->len);
        }

        /* Reminder: len = 0 at this point */
        do {
                /* Reset/Update variables accordingly */
                idxAlreadyStored = false;
                len++;

                /* Compute indexes based on pattern's length */
                for (j = 0; j < charsFilled; j++)
                        cIdxes[j] = chars[j].idx % len;

                /* Compare each values */
                for (i = 0; i < charsFilled; i++) {
                        for (j = i; j < charsFilled; j++) {
                                if (cIdxes[i] == cIdxes[j]) {
                                        /* If index is already stored,
                                         * check if it's occupied
                                         * by the same character
                                         * '-> This case is valid */
                                        if (chars[i].c != chars[j].c)
                                                idxAlreadyStored = true;
                                }
                        }
                }
        } while ( idxAlreadyStored );

        /* Fill up length and Create pattern */
        matchingPattern->len = len;
        for (j = 0; j < len; j++) {
                if (j < charsFilled) {
                        matchingPattern->str[chars[j].idx % len] = chars[j].c;
                } else {
                        matchingPattern->str[j] = chars[0].c;
                }
        }

        return len;
}

int main(void) {
        char const * const fName = "../input.singleLined.txt";
        FILE *fp = NULL;
        uint32_t newlines = 0, lineLenMax = 0;
        pattern lines[MAX_LINES] = { };
        pattern matchingPatterns[MAX_LINES] = { };
        uint32_t i = 0;
        uint32_t acc = 0;
        
        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        newlines = countNewlineAndMaxLineWidth(fp, &lineLenMax);
        printf("There are %u lines and the longest line is %u chars long.\n",
               newlines, lineLenMax);

        readLines(fp, lines, newlines);

        fclose(fp); /* File ptr not needed after this point, so close it */

        #if 0
        printf("Preview of the first lines:\n");
        for (i = 0; i < 10; i++) {
                printf("-%-*s\n", lineLenMax, lines[i].str);
        }
        #endif

        #if 0 /* Isolate function for empty or containing only 1 known char */
        printf("Is there some \"empty\" line or only 1 known char condition in "
               "the first lines?\n");
        for (i = 0; i < (10 < newlines ? 10 : newlines); i++) {
                printf("> %-*s: %s\n",
                lineLenMax, lines[i].str,
                isLineEmptyOrWithOnly1KnownChar(lines[i].str, lines[i].len) ?
                "Yes" : "No");
        }
        #endif

        #if 0 /* Unit testing */
        uint16_t idx = 6;
        TEMP(lines[idx].str, lines[idx].len, matchingPatterns + idx);
        printf("> %-*s: Smallest pattern length is %u and is \"%s\"\n",
               lineLenMax, lines[idx].str,
               matchingPatterns[idx].len, matchingPatterns[idx].str);
        #endif

        /* Reminder: acc = 0 at this point */
        for (i = 0; i < newlines; i++) {
                acc += TEMP(lines[i].str, lines[i].len, matchingPatterns + i);
        }

        printf("Final value: %u, pattern has length: %u\n",
               acc, matchingPatterns->len);
        
        return EXIT_SUCCESS;
}
