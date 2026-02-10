#include "calc.h"

//------------------------------------------------------------------------------

int main(void) {
    //------------------------------------------------------------------------------

    const unsigned int len = 256; 
    char line[len];

    bool should_exit = false;

    while(!should_exit) {
        printf("?> ");
        memset(line, 0, len);
        fgets(line, len, stdin);
        struct lex_ret_t lex = lex_line(line);

        if(lex.should_exit) {
            printf("Exiting...\n");
            should_exit = true;
            continue;
        }

        if(!lex.ok) lex_error(&lex);
        else {
            struct parse_ret_t parse = parse_tokens(&lex);

            if(!parse.ok) parse_error(&parse);
            else {
                // calculation
                printf("--> %f\n", parse.result);
            }
            
        }
        destroy_lex(&lex); // lex must be destroyed before parse
        // if(parse.result != NULL) destroy_parse(&parse);
    }

    return 0;
}