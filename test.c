#include "calc.h"

//------------------------------------------------------------------------------

#define NUM_EXPRESSIONS 20
const char * expressions[NUM_EXPRESSIONS] = {
    "3 4 +",
    "10 2 /",
    "5 1 2 + 4 * + 3 -",
    "2 3 ^",
    "7 3 %",
    "-5 2 *",
    "4.5 1.5 +",
    "3 4 + 2 * 7 /",
    "2 3 4 * +",
    "9 2 3 + *",
    "5 1 2 + 4 ^ + 3 -",
    "10 3 % 6 2 / +",
    "2.5 4 * 1.2 +",
    "8 2 / 3 - 4 2 * +",
    "3 5 8 * 7 + *",
    "-3 -2 * 5 +",
    "6 2 3 ^ / 4 -",
    "15 7 1 1 + - / 3 * 2 1 1 + + -",
    "9 5 2 7 + - * 3 /",
    "4 2 ^ 8 3 % + 5 /"
};

const double results[NUM_EXPRESSIONS] = {
    7.0,
    5.0,
    14.0,
    8.0,
    1.0,
    -10.0,
    6.0,
    2.0,
    14.0,
    45.0,
    83.0,
    4.0,
    11.2,
    9.0,
    141.0,
    11.0,
    -3.25,
    5.0,
    -12.0,
    3.6
};

int main(void) {
    for(int i = 0; i < NUM_EXPRESSIONS; i++) {
        const char * expression = expressions[i];
        printf("[] %s = ", expression);

        struct lex_ret_t lex = lex_line(expression);

        if(!lex.ok) lex_error(&lex);
        else {
            struct parse_ret_t parse = parse_tokens(&lex);

            if(!parse.ok) {
                printf("ERROR!\n");
                parse_error(&parse);
            }
            else printf("%f\n", parse.result);

            if(parse.result == results[i]) printf("PASS\n");
            else printf("FAIL: expected %f\n", results[i]);
        }

        destroy_lex(&lex);
    }

    return 0;
}