#include "calc.h"

#define BUFFER_LEN 512

//------------------------------------------------------------------------------

int main(int argc, char ** argv) {
    //------------------------------------------------------------------------------

    if(argc < 2) {
        printf("USAGE: wcalc <expression>\n");
        return 1;
    }

    char expression[BUFFER_LEN];
    memset(expression, 0, BUFFER_LEN);
    unsigned int expression_pos = 0;

    for(int i = 1; i < argc; i++) {
        char * slice = argv[i];
        expression_pos += strlen(slice);
        strncat(expression, slice, BUFFER_LEN - expression_pos);
        expression_pos++;
        strncat(expression, " ", BUFFER_LEN - expression_pos);
    }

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
    }
    destroy_lex(&lex);

    return 0;
}