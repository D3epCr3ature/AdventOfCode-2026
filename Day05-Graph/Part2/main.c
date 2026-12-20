/**
 * Assumption:
 * - input file is already well formatted <->
 *   - Action in []
 *   - Only 1 action in []
 *   - Not empty
 *
 * - With my input, you should get: 39894698 (for readability: 39'894'698)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <math.h>

#define BRUTE_FORCE        0
#define THROUGH_TRANSITION 1
//#define APPROACH BRUTE_FORCE
#define APPROACH THROUGH_TRANSITION

#define AT_MOST_OP 9

#define OP_OPENING_SYMBOLE      '['
#define OP_CLOSING_SYMBOLE      ']'
#define LONGEST_CMD             4 /* BKSP */
#define CMD_BLOCK_LEN           (LONGEST_CMD + 3) /* Brackets + '\0' */

#define DIGITS_MAX_ON_DISPLAY       4
#define DISPLAY_UPPER_LIMIT     10000
#define DISPLAY_MAX_VALUE       (DISPLAY_UPPER_LIMIT - 1)

typedef enum { NO_OP = 0, APPEND, MULT, DIV, REPLACE, OCT, BKSP } e_Operations;
char const * const e_OpStrings[] = { "NO_OP", "APPEND", "MULT", "DIV",
                                     "REPLACE", "OCT", "BKSP" };

typedef struct {
        char str[CMD_BLOCK_LEN];
        e_Operations op;
        uint32_t (*fn)(uint32_t *v, uint8_t A, uint8_t B);
        uint8_t A;
        uint8_t B;      /* In case of REPLACE op. */
} s_Operation;

#define CALL_FN(S_OP, VAL) S_OP.fn(VAL, S_OP.A, S_OP.B)

typedef struct {
        uint32_t *arr;
        uint32_t size;
        uint32_t capacity;
} customArr;

static inline uint8_t digitToUint8(char c) {
        return ((c >= '0') && (c <= '9')) ? c - '0': c;
}

static inline uint32_t primitivePow(uint32_t base, uint8_t exp) {
        uint8_t  i = 0;
        uint32_t res = 1;

        if (exp == 0)   return 1;

        for (i = 0; i < exp; i++) {
                res *= base;
        }

        return res;
}

void appendToArray(customArr *arr, uint32_t val) {
        uint32_t i = 0;

        for (i = 0; i < arr->size; i++) {
                if (val == arr->arr[i]) {
                        /* Already in array, leave */
                        return;
                }
        }
        
        arr->arr[arr->size++] = val;
}

uint16_t countOperations(FILE *fp) {
        uint16_t res = 0;
        int c = 0;

        rewind(fp);

        do {
                c = fgetc(fp);

                if (c == OP_OPENING_SYMBOLE) {
                        res++;
                }
        } while (c != EOF);

        return res;
}

uint32_t fancyAppend(uint32_t *fancyVal, uint8_t A,
                     __attribute__((unused)) uint8_t B) {
        uint32_t tmp = *fancyVal * 10 + A;

        if (tmp >= DISPLAY_UPPER_LIMIT) {
                /* Return un-modified fancyVal */
                return *fancyVal;
        }

        *fancyVal *= 10;
        *fancyVal += A;
        return *fancyVal;
}

uint32_t fancyMult(uint32_t *fancyVal, uint8_t A,
                   __attribute__((unused)) uint8_t B) {
        uint32_t tmp = *fancyVal * A;

        if (tmp >= DISPLAY_UPPER_LIMIT) {
                /* Return un-modified fancyVal */
                return *fancyVal;
        }

        *fancyVal *= A;
        return *fancyVal;
}

uint32_t fancyDiv(uint32_t *fancyVal, uint8_t A,
                  __attribute__((unused)) uint8_t B) {
        *fancyVal /= A;
        return *fancyVal;
}

uint32_t fancyBksp(uint32_t *fancyVal,
                   __attribute__((unused)) uint8_t A,
                   __attribute__((unused)) uint8_t B) {
        *fancyVal /= 10;
        return *fancyVal;
}

uint32_t fancyOct(uint32_t *fancyVal,
                  __attribute__((unused)) uint8_t A,
                  __attribute__((unused)) uint8_t B) {
        uint32_t res = 0;
        uint32_t divRes =  0, remains = 0;
        uint8_t  base   = 10, exp = 0;
        uint32_t tmp = *fancyVal;

        do {
                divRes  = tmp / 8;
                remains = tmp - 8*divRes;

                res += remains * primitivePow(base, exp++);

                tmp /= 8;
        } while (divRes != 0);

        if (res >= DISPLAY_UPPER_LIMIT) {
                /* Return un-modified fancyVal */
                return *fancyVal;
        }

        *fancyVal = res;
        return res;
}

uint32_t fancyReplace(uint32_t *fancyVal, uint8_t A, uint8_t B) {
        uint8_t i = 0;
        uint8_t nDigits = (*fancyVal == 0) ? ( 1 ) :
                          ( uint8_t)(log10((double)(*fancyVal)) + 1 );
        uint8_t digit   = 0;
        uint32_t tmp    = 0;
        uint32_t base  = 10;

        for (i = 0; i < nDigits; i++) {
                digit = *fancyVal % 10; /* Keep only unit       */
                if (digit == A)         /* and try replacing it */
                        digit = B;

                tmp += digit * primitivePow(base, i);

                *fancyVal /= 10;        /* Remove unit */
        }

        *fancyVal = tmp;
        return *fancyVal;
}

static inline void fancyReset(uint32_t *fancyVal) {
        *fancyVal = 0;
}

s_Operation *parseFile(FILE *_fp, uint16_t *_nOps) {
        s_Operation *ops = NULL;
        uint16_t nOps = 0, cmd = 0;
        uint16_t i = 0, strIdx = 0;
        int c = 0;

        nOps = countOperations(_fp);

        ops = (s_Operation *) calloc(nOps, sizeof(*ops));
        if ( !ops ) {
                printf("Allocating operations' array failed...\n");
                return ops;
        }

        rewind(_fp);

        /* Reminder: cmd = 0 at this point */
        do {
                /* Set a default value */
                ops[cmd].op = NO_OP;
                ops[cmd].fn = NULL;

                /* Expect the opening bracket */
                strIdx = 0;
                ops[cmd].str[strIdx]   = fgetc(_fp);

                ops[cmd].str[++strIdx] = fgetc(_fp);
                /* Start with functions (oct, bksp, ...) */
                if ( (ops[cmd].str[strIdx] == 'o') || /* ~~~~~~~~~~~~~~~~~~~~ */
                     (ops[cmd].str[strIdx] == 'O') ) {
                        for (i = 0; i < 2; i++) /* Remains of "oct" */
                                ops[cmd].str[++strIdx] = fgetc(_fp);

                        ops[cmd].op = OCT;
                        ops[cmd].fn = fancyOct;

                        goto CLOSING_SYMBOL_CHECK;
                } else if ( (ops[cmd].str[strIdx] == 'b') || /* ~~~~~~~~~~~~~ */
                            (ops[cmd].str[strIdx] == 'B') ) {
                        for (i = 0; i < 3; i++) /* Remains of "bksp" */
                                ops[cmd].str[++strIdx] = fgetc(_fp);

                        ops[cmd].op = BKSP;
                        ops[cmd].fn = fancyBksp;

                        goto CLOSING_SYMBOL_CHECK;
                } else if (ops[cmd].str[strIdx] == '*') { /* ~~~~~~~~~~~~~~~~ */
                        ops[cmd].op = MULT;
                        ops[cmd].fn = fancyMult;
                        
                        /* Expect number, but parse it below */
                        ops[cmd].str[++strIdx] = fgetc(_fp);
                } else if (ops[cmd].str[strIdx] == '/') { /* ~~~~~~~~~~~~~~~~ */
                        ops[cmd].op = DIV;
                        ops[cmd].fn = fancyDiv;

                        /* Expect number, but parse it below */
                        ops[cmd].str[++strIdx] = fgetc(_fp);
                }

                if ( (ops[cmd].str[strIdx] >= '0') && /* ~~~~~~~~~~~~~~~~~~~~ */
                     (ops[cmd].str[strIdx] <= '9') ) {
                        ops[cmd].A = digitToUint8(ops[cmd].str[strIdx]);

                        c = fgetc(_fp);
                        if (c == '-') { /* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
                                /* Replace op. */
                                ops[cmd].op = REPLACE;
                                ops[cmd].fn = fancyReplace;

                                ops[cmd].str[++strIdx] = c;         /* '-' */
                                ops[cmd].str[++strIdx] = fgetc(_fp); /* '>' */

                                ops[cmd].str[++strIdx] = fgetc(_fp);
                                ops[cmd].B = digitToUint8(ops[cmd].str[strIdx]);
                        } else { /* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
                                /* Avoid MULT/DIV ops overwrite */
                                if ( (ops[cmd].op != MULT) &&
                                     (ops[cmd].op != DIV) ) {
                                        /* Not replace op. */
                                        ops[cmd].op = APPEND;
                                        ops[cmd].fn = fancyAppend;
                                }

                                /* Rollback before fgetc */
                                ungetc(c, _fp);
                        }
                }

CLOSING_SYMBOL_CHECK:
                ops[cmd].str[++strIdx] = fgetc(_fp);
                if (ops[cmd].str[strIdx] == OP_CLOSING_SYMBOLE) {
                        ops[cmd].str[++strIdx] = '\0';
                        cmd++;            /* Cmd completed */

                        (void) fgetc(_fp); /* Skip space between cmds */
                }
        } while (cmd < nOps);

        *_nOps = nOps;
        return ops;
}

bool canOpBeSkipped(s_Operation *op, uint32_t val) {
        return (val == 0) && (op->op != APPEND && op->op != REPLACE);
}

#if APPROACH == BRUTE_FORCE
/* Brute-force exploration */
/* Note: ! Very VERY BAD approach ! As it doesn't currently check
 *                                  which value has been seen or not...
 *       Like it had an order of O(n^n), maybe even O(n^inf) xD
 *       (Algorithm never was my strong suit, whereas structure is. x)
 *        But glad to be able to face them more and more and
 *        getting a better reasoning each time!! ) */
uint32_t computeSequence(s_Operation *ops, uint16_t nOps, uint32_t val,
                         uint8_t currentLvl, uint8_t maxDepth, customArr *res) {
        uint16_t i = 0;
        uint32_t tmp = 0;

        if (currentLvl == maxDepth) {
                return val;
        }

        for (i = 0; i < nOps; i++) {
                tmp = val;

                /* Small optimization to avoid computing special
                 * function that results in 0 */
                if ( canOpBeSkipped(ops+i, tmp) ) {
                        continue;
                }

                CALL_FN(ops[i], &tmp);

                (void) computeSequence(ops, nOps, tmp,
                                       currentLvl+1, maxDepth, res);

                appendToArray(res, tmp);
        }

        return tmp;
}
#endif

#if APPROACH == THROUGH_TRANSITION
/* Using operations as transition instead of trying all combination */
/* Note: - The tail will forward each time a value is queued
 *       - The head will forward after every operation has been tested 
 *         on the current value in the queue */
bool *explore(s_Operation *ops, uint16_t nOps) {
        uint16_t head = 0, tail = 0;
        uint32_t val  = 0, next = 0;
        uint16_t i = 0;
        uint32_t queue[DISPLAY_UPPER_LIMIT] = { 0 };
        bool *seen = NULL;

        seen = (bool *) calloc(DISPLAY_UPPER_LIMIT, sizeof(*seen));
        if ( !seen ) {
                printf("Allocating seen array failed...\n");
                return seen;
        }

        /* Start by introducing the first value (here, 0),
         * in order to give a starting point to tail */
        seen[0]       = true;
        queue[tail++] = 0;

        while (head < tail) {
                val = queue[head++];

                /* For each operation on value .. */
                for (i = 0; i < nOps; ++i) {
                        next = val;

                        if ( canOpBeSkipped(ops + i, next) )
                                continue;

                        /* The functions invoked by CALL_FN embeds the display
                         * limit check, so next is always guaranteed to be
                         * a valid index into seen. */
                        CALL_FN(ops[i], &next);

                        /* .. check if its result has not been seen yet */
                        if ( !seen[next] ) {
                                /* If it hasn't, mark it as seen */
                                seen[next]    = true;
                                /* And queue the next starting point */
                                queue[tail++] = next;
                        }
                }
        }

        return seen;
}
#endif

int main(void) {
        char const * const fName = "../input.txt";
        FILE *fp = NULL;
        s_Operation *ops = NULL;
        uint16_t nOps = 0;
        #if APPROACH == BRUTE_FORCE
        customArr res = { };
        #endif
        #if APPROACH == THROUGH_TRANSITION
        bool *seen = NULL;
        #endif
        uint32_t acc = 0;
        uint16_t i = 0;
        
        fp = fopen(fName, "r");
        if ( ! fp ) {
                printf("File \"%s\" could not be opened.\n", fName);
                return EXIT_FAILURE;
        }

        ops = parseFile(fp, &nOps);
        fclose(fp); /* File ptr not needed after this point, so close it */
        if ( !ops ) {
                return EXIT_FAILURE;
        }

        printf("Here's the file's operations:\n");
        for (i = 0; i < nOps; i++) {
                printf("Cmd[%u]: %*s ", i, CMD_BLOCK_LEN-1, ops[i].str);
                printf("Parsed op.: \"%s\"", e_OpStrings[ops[i].op]);
                if ((ops[i].op == OCT) || (ops[i].op == BKSP)) {
                        printf("\n");
                        continue;
                }

                printf(" with A[%u]", ops[i].A);
                if (ops[i].op == REPLACE)
                        printf(" and B[%u]", ops[i].B);

                printf("\n");
        }

        printf("Fancy microwave's display shows at most %u digits.\n",
               DIGITS_MAX_ON_DISPLAY);
        printf("So, maximal value that could be displayed is: %u.\n",
               DISPLAY_MAX_VALUE);
        printf("All operations that would trigger the display to exceed "
               "this value will have no effect!\n");

        #if APPROACH == BRUTE_FORCE
        res.capacity = primitivePow(nOps, AT_MOST_OP);
        res.size = 0;
        res.arr  = (uint32_t *) calloc(res.capacity, sizeof(*res.arr));
        if ( !res.arr ) {
                printf("Failed to allocate the stored result array...\n");
                free(ops);
                return EXIT_FAILURE;
        }

        /* Recursive/Brute-force approach */
        for (i = 0; i < 6*AT_MOST_OP; i++)
                (void) computeSequence(ops, nOps, 0, 0, i, &res);

        printf("Stored result(s):\n");
        for (i = 0; i < res.size; i++) {
                printf("> %u\n", res.arr[i]);
                acc += res.arr[i];
        }

        free(res.arr);
        #endif

        #if APPROACH == THROUGH_TRANSITION
        seen = explore(ops, nOps);
        for (i = 0; i < DISPLAY_UPPER_LIMIT; i++) {
                if ( seen[i] )
                        acc += i;
        }

        free(seen);
        #endif

        printf("The highest value the Elves could reached is: %u\n", acc);

        free(ops);
        return EXIT_SUCCESS;
}

