/**
 * Assumption:
 * - input file is already well formatted <->
 *   - Action in []
 *   - Only 1 action in []
 *   - Not empty
 *
 * - With my input, you should get: 26346 (for readability: 26'346)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <math.h>

#define AT_MOST_OP 3

#define OP_OPENING_SYMBOLE      '['
#define OP_CLOSING_SYMBOLE      ']'
#define LONGEST_CMD             4 /* BKSP */
#define CMD_BLOCK_LEN           (LONGEST_CMD + 3) /* Brackets + '\0' */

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

//uint32_t fancyAppend(uint32_t *fancyVal, uint8_t A) {
uint32_t fancyAppend(uint32_t *fancyVal, uint8_t A,
                     __attribute__((unused)) uint8_t B) {
        *fancyVal *= 10;
        *fancyVal += A;
        return *fancyVal;
}

//uint32_t fancyMult(uint32_t *fancyVal, uint8_t A) {
uint32_t fancyMult(uint32_t *fancyVal, uint8_t A,
                   __attribute__((unused)) uint8_t B) {
        *fancyVal *= A;
        return *fancyVal;
}

//uint32_t fancyDiv(uint32_t *fancyVal, uint8_t A) {
uint32_t fancyDiv(uint32_t *fancyVal, uint8_t A,
                  __attribute__((unused)) uint8_t B) {
        *fancyVal /= A;
        return *fancyVal;
}

//uint32_t fancyBksp(uint32_t *fancyVal) {
uint32_t fancyBksp(uint32_t *fancyVal,
                   __attribute__((unused)) uint8_t A,
                   __attribute__((unused)) uint8_t B) {
        *fancyVal /= 10;
        return *fancyVal;
}

//uint32_t fancyOct(uint32_t *fancyVal) {
uint32_t fancyOct(uint32_t *fancyVal,
                  __attribute__((unused)) uint8_t A,
                  __attribute__((unused)) uint8_t B) {
        uint32_t res = 0;
        uint32_t divRes =  0, remains = 0;
        uint8_t  base   = 10, exp = 0;

        do {
                divRes  = *fancyVal / 8;
                remains = *fancyVal - 8*divRes;

                res += remains * primitivePow(base, exp++);

                *fancyVal /= 8;
        } while (divRes != 0);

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

void fancyReset(uint32_t *fancyVal) {
        while (*fancyVal != 0)
                *fancyVal /= 10;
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
                        if (c == '-') {
                                /* Replace op. */
                                ops[cmd].op = REPLACE;
                                ops[cmd].fn = fancyReplace;

                                ops[cmd].str[++strIdx] = c;         /* '-' */
                                ops[cmd].str[++strIdx] = fgetc(_fp); /* '>' */

                                ops[cmd].str[++strIdx] = fgetc(_fp);
                                ops[cmd].B = digitToUint8(ops[cmd].str[strIdx]);
                        } else {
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

int main(void) {
        char const * const fName = "../input.txt";
        FILE *fp = NULL;
        s_Operation *ops = NULL;
        uint16_t nOps = 0;
        customArr res = { };
        uint32_t tmp  = 0, acc = 0;
        uint32_t fnRes1 = 0, fnRes2 = 0, fnRes3 = 0;
        uint16_t i = 0, j = 0, k = 0;
        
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
        
        #if 0
        printf("Quick functions unit tests...\n");
        uint32_t v = 0;
        printf("Initial state   : v[%5u]\n", v);
        printf("- Append     [5]: v[%5u]\n", fancyAppend(&v, 5));
        printf("- Append     [3]: v[%5u]\n", fancyAppend(&v, 3));

        printf("- Mult      [*4]: v[%5u]\n", fancyMult(&v, 4));
        printf("- Div       [/2]: v[%5u]\n", fancyDiv(&v, 2));

        printf("- Mult      [*7]: v[%5u]\n", fancyMult(&v, 7));
        printf("- Mult      [*7]: v[%5u]\n", fancyMult(&v, 7));
        printf("- Mult      [*7]: v[%5u]\n", fancyMult(&v, 7));

        printf("- Replace [3->8]: v[%5u]\n", fancyReplace(&v, 3, 8));
        printf("- Replace [8->2]: v[%5u]\n", fancyReplace(&v, 8, 2));

        printf("-         [bksp]: v[%5u]\n", fancyBksp(&v));
        printf("-         [bksp]: v[%5u]\n", fancyBksp(&v));

        printf("-          [oct]: v[%5u]\n", fancyOct(&v));
        #endif

        printf("Total possible permutations, with %u elements:\n", nOps);
        for (i = 0; i < AT_MOST_OP; i++) {
                printf("[%u]: %u possibilites\n", i+1, primitivePow(nOps, i+1));
        }
        res.capacity = primitivePow(nOps, AT_MOST_OP);
        /*for (i = 0; i < totalPerm; i++) {
                printf("[%u][%u][%u]\n", (i / 81) % 9,
                                         (i /  9) % 9,
                                                i % 9);
        }*/
        res.size = 0;
        res.arr  = (uint32_t *) calloc(res.capacity, sizeof(*res.arr));
        if ( !res.arr ) {
                printf("Failed to allocate the stored result array...\n");
                free(ops);
                return EXIT_FAILURE;
        }

        // BEFORE LOOPING ON AT_MOST_OP, TRY INDIVIDUALLY
        /*for (i = 1; i <= AT_MOST_OP-1; i++) {
                printf("With [%u] cmd(s):\n", i);
                for (j = 0; j < nOps; j++) {
                        fancyReset(&tmp);
                        printf("> CMD%s: res[%u]\n", ops[j].str,
                                                     CALL_FN(ops[j], &tmp));
                        
                }
        }*/
        printf("With [%u] cmd...\n", 1);
        for (i = 0; i < nOps; i++) {
                fancyReset(&tmp);

                fnRes1 = CALL_FN(ops[i], &tmp);

                /*printf("> Op.%*s: res[%u]\n", CMD_BLOCK_LEN, ops[i].str,
                                              fnRes1);*/
                appendToArray(&res, fnRes1);
        }
        
        printf("With [%u] cmds...\n", 2);
        for (i = 0; i < nOps; i++) {
                //fancyReset(&tmp);
                tmp = 0;

                fnRes1 = CALL_FN(ops[i], &tmp);
                
                for (j = 0; j < nOps; j++) {
                        tmp = fnRes1;

                        /* Small optimization to avoid computing special
                         * function that results in 0 */
                        if ( canOpBeSkipped(ops+j, tmp) ) {
                                /*printf("> Op.%*s%*s: Skipped...\n",
                                       CMD_BLOCK_LEN, ops[i].str,
                                       CMD_BLOCK_LEN, ops[j].str);*/
                                continue;
                        }

                        fnRes2 = CALL_FN(ops[j], &tmp);

                        /*printf("> Op.%*s%*s: res[%u]\n",
                               CMD_BLOCK_LEN, ops[i].str,
                               CMD_BLOCK_LEN, ops[j].str,
                               tmp);*/

                        appendToArray(&res, fnRes2);
                }
        }

        printf("With [%u] cmds...\n", 3);
        for (i = 0; i < nOps; i++) {
                //fancyReset(&tmp);
                tmp = 0;

                fnRes1 = CALL_FN(ops[i], &tmp);
                
                for (j = 0; j < nOps; j++) {
                        tmp = fnRes1;

                        fnRes2 = CALL_FN(ops[j], &tmp);

                        for (k = 0; k < nOps; k++) {
                                tmp = fnRes2;

                                /* Small optimization to avoid computing special
                                 * function that results in 0 */
                                if ( canOpBeSkipped(ops+k, tmp) ) {
                                        continue;
                                }

                                fnRes3 = CALL_FN(ops[k], &tmp);

                                /*printf("> Op.%*s%*s%*s: res[%u]\n",
                                       CMD_BLOCK_LEN, ops[i].str,
                                       CMD_BLOCK_LEN, ops[j].str,
                                       CMD_BLOCK_LEN, ops[k].str,
                                       tmp);*/

                                appendToArray(&res, fnRes3);
                        }
                }
        }

        for (i = 0; i < res.size; i++) {
                acc += res.arr[i];
        }

        printf("The highest value the Elves could reached is: %u\n", acc);

        free(res.arr);
        free(ops);
        return EXIT_SUCCESS;
}
