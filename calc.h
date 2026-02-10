#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
// #include <stdarg.h>
// #include <stdbool.h>
// #include <assert.h>

typedef enum {
    TOK_NUMBER = -1,
    TOK_OTHERWISE = 0,
    TOK_ADDITION = 1,
    TOK_MINUS,  // the parser will determine whether tokens of TOK_MINUS are negatives or subtractions
    TOK_MULTIPLICATION,
    TOK_DIVISION,
    TOK_MODULUS,
    TOK_POWER,
    // TOK_LEFT,
    // TOK_RIGHT,
} TokenType;

typedef struct {
    char * str;
    size_t size;
    TokenType type;
} Token;

// struct Node {
//     Token * value;
//     struct Node * left;
//     struct Node * right;
//     struct Node * parent;
// };

// typedef struct Node Node;

//------------------------------------------------------------------------------

typedef enum {
    LEX_OK = -1,
    LEX_NO_TOKENS,
    LEX_BAD_MINUS,
    LEX_UNKNOWN_TOKEN,
    LEX_FUCKED
} LexerError;

struct lex_ret_t {
    bool ok;
    bool should_exit;
    Token * result;
    unsigned int num_tokens;
    LexerError error;
};

struct lex_ret_t lex_line(const char * line);
void destroy_lex(struct lex_ret_t * lex);

typedef enum {
    PARSE_OK = -1,
    PARSE_BAD_START,
    PARSE_STACK_TOO_SHORT,
    PARSE_UNRECOGNIZED_TOKEN,
    PARSE_STATEMENT_INCOMPLETE,
    PARSE_FUCKED
} ParseError;

struct parse_ret_t {
    bool ok;
    double result;
    ParseError error;
};

struct parse_ret_t parse_tokens(const struct lex_ret_t * lex);
void destroy_parse(struct parse_ret_t * parse);

void print_output(double result);
void parse_error(const struct parse_ret_t * parse);
void lex_error(const struct lex_ret_t * lex);

static char * lex_error_str(const LexerError error);
static char * parse_error_str(const ParseError error);
static char * token_type_str(const TokenType type);

static bool is_number_constructible(const char c);
static bool is_word_constructible(const char c);

//------------------------------------------------------------------------------

struct lex_ret_t lex_line(const char * line) {
    struct lex_ret_t output = { .ok = true, .should_exit = false, .error = LEX_OK, .result = NULL };
    const size_t len = strlen(line);

    if(len >= 1) {
        if(line[0] == 'q') {
            output.should_exit = true;
            return output;
        }
    }

    Token * tokens = malloc(sizeof(Token));
    unsigned int num_tokens = 0;
    // lex this character-by-character
    for(int i = 0; (size_t) i < len; i++) {
        const char c = line[i];

        if(c == ' ') continue;
        if(c == '\n') break;

        // simple single-character matching
        TokenType type_simple = TOK_NUMBER;
        bool is_simple;
        switch(c) {
            case '+': type_simple = TOK_ADDITION; is_simple = true; break;
            case '-': type_simple = TOK_MINUS; is_simple = true; break;
            case '*': type_simple = TOK_MULTIPLICATION; is_simple = true; break;
            case '/': type_simple = TOK_DIVISION; is_simple = true; break;
            case '%': type_simple = TOK_MODULUS; is_simple = true; break;
            case '^': type_simple = TOK_POWER; is_simple = true; break;
            // case '(': type_simple = TOK_LEFT; is_simple = true; break;
            // case ')': type_simple = TOK_RIGHT; is_simple = true; break;
            default: is_simple = false;
        }

        if(type_simple == TOK_MINUS) {
            char next_c = line[i + 1];
            if(is_number_constructible(next_c) && !(next_c == '-')) {
                is_simple = false;
                type_simple = TOK_NUMBER;
            }
        }

        if(is_simple) {
            Token token = { 0 };
            token.str = malloc(2 * sizeof(char));
            token.str[0] = c;
            token.str[1] = 0;
            token.size = 2;
            token.type = type_simple;

            num_tokens++;
            tokens = realloc(tokens, num_tokens * sizeof(Token));
            tokens[num_tokens - 1] = token;

            continue; // skip building numbers and all that
        }

        // building numbers and shit
        if(is_number_constructible(c)) {
            // begin lookahead
            unsigned int num_len = 1;
            {
                char next_c = line[i + num_len];
                while(is_number_constructible(next_c)) {
                    num_len++;
                    next_c = line[i + num_len];
                }
            }

            char * num_str = malloc(sizeof(char) * (num_len + 1));
            memset(num_str, 0, num_len + 1);
            memcpy(num_str, line + (unsigned char) i, num_len);

            Token token = { 0 };
            token.str = num_str;
            token.size = num_len + 1;
            token.type = TOK_NUMBER;

            if(strcmp("-", num_str) == 0) {
                // because of the way negative numbers are lexed above, "1 -- 1" will return:
                // "1" (NUMBER), "-" (MINUS) - (NUMBER) 1 (NUMBER)
                // this will catch that and error, because "1 -- 1" should be nonsense
                // ideally we would lex "--" as a word and then throw that way, but this is good enough
                token.type = TOK_MINUS;
                output.error = LEX_BAD_MINUS;
                output.ok = false;
            } else if(num_str[num_len - 1] == '-') {
                // this is to catch "1- -1"
                // "1-" (NUMBER), "-" (MINUS), "1" (NUMBER)
                // this is nonsense and will error out
                output.error = LEX_BAD_MINUS;
                token.type = TOK_OTHERWISE;
                output.ok = false;
            }

            num_tokens++;
            tokens = realloc(tokens, num_tokens * sizeof(Token));
            tokens[num_tokens - 1] = token;

            i += (num_len - 1);
        } else if(is_word_constructible(c)) { // these are invalid tokens but i'd rather group them into one since i might want functions later
            // begin lookahead
            unsigned int word_len = 1;
            {
                char next_c = line[i + word_len];
                while(is_word_constructible(next_c)) {
                    word_len++;
                    next_c = line[i + word_len];
                }
            }

            char * word_str = malloc(sizeof(char) * (word_len + 1));
            memset(word_str, 0, word_len + 1);
            memcpy(word_str, line + (unsigned char) i, word_len);

            Token token = { 0 };
            token.str = word_str;
            token.size = word_len + 1;
            token.type = TOK_OTHERWISE;

            output.error = LEX_UNKNOWN_TOKEN;
            output.ok = false;

            num_tokens++;
            tokens = realloc(tokens, num_tokens * sizeof(Token));
            tokens[num_tokens - 1] = token;

            i += (word_len - 1);
        } else {
            Token token = { 0 };
            token.str = malloc(2 * sizeof(char));
            token.str[0] = c;
            token.str[1] = 0;
            token.size = 2;
            token.type = TOK_OTHERWISE;

            output.error = LEX_UNKNOWN_TOKEN;
            output.ok = false;

            num_tokens++;
            tokens = realloc(tokens, num_tokens * sizeof(Token));
            tokens[num_tokens - 1] = token;
        }
    }

    // {
    //     for(unsigned int i = 0; i < num_tokens; i++) {
    //         printf("%-3d: %15s (%s)\n", i, tokens[i].str, token_type_str(tokens[i].type));
    //     }
    // }

    if(num_tokens == 0) {
        output.result = NULL;
        output.ok = false;
        output.error = LEX_NO_TOKENS;
    } else {
        output.result = tokens;
        // output.ok = true;
        output.should_exit = false;
        output.num_tokens = num_tokens;
        // output.error = LEX_OK;
    }

    return output;
}

void destroy_lex(struct lex_ret_t * lex) {
    for(unsigned int i = 0; i < lex->num_tokens; i++) {
        Token t = lex->result[i];
        free(t.str);
    }
    free(lex->result);
}

void lex_error(const struct lex_ret_t * lex) {
    switch(lex->error) {
        case LEX_OK: {
            fprintf(stderr, "Lexer Error: %s was returned, but this should not result in an error; this is probably an implementation error.\n", lex_error_str(lex->error));
            break;
        }
        case LEX_UNKNOWN_TOKEN: {
            fprintf(stderr, "Lexer Error: %s was returned, meaning the lexer encountered at least one character it cannot understand.\n", lex_error_str(lex->error));

            for(unsigned int i = 0; i < lex->num_tokens; i++) {
                Token t = lex->result[i];
                
                if(t.type == TOK_OTHERWISE) {
                    fprintf(stderr, "\t[%d]: %s\n", i, t.str);
                }
            }
            break;
        }
        case LEX_BAD_MINUS: {
            fprintf(stderr, "Lexer Error: %s was returned, meaning something has gone wrong with negative/subtraction lexing.\n\tThe lexer checks for two incorrect inputs: \"1- -1\" and \"1 -- 1\".\n\tBoth of these are incorrect and will be caught by the lexer; this is because space is semantically meaningful in constructing numbers.\n", lex_error_str(lex->error));
            break;
        }
        case LEX_NO_TOKENS: {
            // fprintf(stderr, "Lexer Error: %s was returned, meaning the lexer found no tokens it could understand.\n", lex_error_str(lex.error));
            break;
        }
        case LEX_FUCKED: {
            fprintf(stderr, "Lexer Error: %s was returned. It's so over. It's not even funny.\n", lex_error_str(lex->error));
            break;
        }
        default: {
            fprintf(stderr, "Lexer Error: an unknown error (%d) was thrown; this is probably an implementation mistake.\n", lex->error);
        }
    }
}

struct parse_ret_t parse_tokens(const struct lex_ret_t * lex) {
    struct parse_ret_t output = { .ok = true, .error = PARSE_OK, .result = 0.0f };

    // we know lex.num_tokens > 0 because lex_line() checks this before returning
    if(lex->result[0].type != TOK_NUMBER) {
        // all expressions must begin with a number
        output.error = PARSE_BAD_START;
        output.ok = false;
        output.result = lex->result[0].type;
        return output;
    }

    double stack[lex->num_tokens];
    memset(stack, 0, sizeof(double) * lex->num_tokens);
    unsigned int stack_height = 0;

    for(unsigned int i = 0; i < lex->num_tokens; i++) {
        Token tok = lex->result[i];

        // {
        //     for(unsigned int i = 0; i < stack_height; i++) {
        //         printf("\t[%2d]: %f\n", i, stack[i]);
        //     }
        //     printf("\n");
        // }

        if(tok.type == TOK_NUMBER) {
            stack[stack_height] = strtod(tok.str, NULL);
            stack_height++;
        } else if(tok.type > 0) { // TOK_NUMBER = -1, TOK_OTHERWISE = 0, so everything greater is a valid operator
            // perform operations; the lexer SHOULD have filtered out any ambiguity between negation and subtraction before this point
            // as such, for now (2/10/26) there are only two-value operators (negation is not an operation)
            // negation should probably be parsed as an operation
            // but to make that clean, i'd have to do what texas instruments calculators do and have two separate symbols for that... (?)
            
            // {
            //     for(unsigned int i = 0; i < stack_height; i++) {
            //         printf("\t[%2d]: %f\n", i, stack[i]);
            //     }
            //     printf("\n");
            // }

            if(stack_height < 2) {
                // this is something like "1 +"
                // this is nonsense

                {
                    for(unsigned int i = 0; i < stack_height; i++) {
                        printf("\t[%2d]: %f\n", i, stack[i]);
                    }
                    printf("\n");
                }

                output.error = PARSE_STACK_TOO_SHORT;
                output.ok = false;
                output.result = tok.type;
                return output;
            }

            double a = stack[stack_height - 2];
            double b = stack[stack_height - 1];
            // nothing but numbers are on the stack, so we need not check...

            // {
            //     printf("\t: %f %s %f ", a, tok.str, b);
            // }

            double r = 0.0f;

            switch(tok.type) {
                case TOK_ADDITION: r = a + b; break;
                case TOK_MINUS: r = a - b; break;
                case TOK_MULTIPLICATION: r = a * b; break;
                case TOK_DIVISION: r = a / b; break;
                case TOK_MODULUS: r = fmod(a, b); break;
                case TOK_POWER: r = pow(a, b); break;
                default: {
                    output.ok = false;
                    output.error = PARSE_UNRECOGNIZED_TOKEN;
                    output.result = tok.type;
                    return output;
                }
            }

            // {
            //     printf("= %f\n", r);
            // }

            stack_height--;
            stack[stack_height - 1] = r;
            stack[stack_height] = 0;

            // {
            //     for(unsigned int i = 0; i < stack_height; i++) {
            //         printf("\t[%2d]: %f\n", i, stack[i]);
            //     }
            //     printf("\n");
            // }
        }
    }
    
    if(stack_height > 1) {
        // too many number on the stack left, so not enough operations have been performed
        // this is usually the user's fault (?)
        output.ok = false;
        output.error = PARSE_STATEMENT_INCOMPLETE;
        output.result = stack_height;
    }

    output.result = stack[0];
    return output;
}

// static void destroy_tree(Node * root) {
//     if(root == NULL) return;
//     destroy_tree(root->left);
//     destroy_tree(root->right);

//     free(root); // we do not free the data pointed to in root->value, because destroy_lex() already does it (so long as it is called before this function...)
// }

void parse_error(const struct parse_ret_t * parse) {
    switch(parse->error) {
        case PARSE_OK: {
            fprintf(stderr, "Parser Error: %s was returned, but this should not be an error; this is probably an implementation mistake.\n", parse_error_str(parse->error));
            break;
        }
        case PARSE_BAD_START: {
            fprintf(stderr, "Parser Error: %s was returned, which means the statement was not initiated correctly. Expressions can only begin with a number.\n\tThe encountered token was of type %s.\n", parse_error_str(parse->error), token_type_str((const TokenType) (int) parse->result));
            // fprintf(stderr, "\tToken found: %s (%s)\n", parse->result->value->str, token_type_str(parse->result->value->type));
            break;
        }
        case PARSE_STACK_TOO_SHORT: {
            fprintf(stderr, "Parser Error: %s was returned, which means the stack was too short.\n\tSomething like \"1 +\" is nonsense, because + takes two arguments.\n\tThe stack is 'too short' because there are not enough numbers to operate on.\n\tThe parser was working on a token of type %s.\n", parse_error_str(parse->error), token_type_str((const TokenType) (int) parse->result));
            break;
        }
        case PARSE_UNRECOGNIZED_TOKEN: {
            fprintf(stderr, "Parser Error: %s was returned, which means the parser encountered an operator token it doesn't recognize.\n\tThe passed token type was %d.\n", parse_error_str(parse->error), (int) parse->result);
            break;
        }
        case PARSE_STATEMENT_INCOMPLETE: {
            fprintf(stderr, "Parser Error: %s was returned, whcih means the statement provided was incomplete; %d values were on the stack, but there should be only one.\n", parse_error_str(parse->error), (int) parse->result);
            break;
        }
        case PARSE_FUCKED: {
            fprintf(stderr, "Parser Error: %s was returned, which means Godzilla has eaten your computer.\n", parse_error_str(parse->error));
            break;
        }
        default: {
            fprintf(stderr, "Parser Error: an unknown error (%d) was thrown; this is probably an implementation mistake.\n", parse->error);
        }
    }
}

//------------------------------------------------------------------------------

// matches 0..9, '.'
static bool is_number_constructible(const char c) {
    return ((c >= '0') && (c <= '9')) || (c == '.') || (c == '-');
}

// matches a-z, A-Z
static bool is_word_constructible(const char c) {
    return (((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z')));
}

static char * lex_error_str(const LexerError error) {
    static char * output;

    switch(error) {
        case LEX_UNKNOWN_TOKEN: output = "LEXER: UNKNOWN TOKEN"; break;
        case LEX_NO_TOKENS: output = "LEXER: NO TOKENS"; break;
        case LEX_BAD_MINUS: output = "LEXER: BAD MINUS"; break;
        case LEX_FUCKED: output = "LEXER: FUCKED"; break;
        case LEX_OK: output = "LEXER: OK"; break;
        default: output = "UNKNOWN LEXER ERROR";
    }

    return output;
}

static char * parse_error_str(const ParseError error) {
    static char * output;

    switch(error) {
        case PARSE_STATEMENT_INCOMPLETE: output = "PARSER: STATEMENT INCOMPLETE"; break;
        case PARSE_UNRECOGNIZED_TOKEN: output = "PARSER: UNRECOGNIZED TOKEN"; break;
        case PARSE_STACK_TOO_SHORT: output = "PARSER: STACK TOO SHORT"; break;
        case PARSE_BAD_START: output = "PARSER: BAD START"; break;
        case PARSE_FUCKED: output = "PARSER: FUCKED"; break;
        case PARSE_OK: output = "PARSER: OK"; break;
        default: output = "UNKNOWN PARSER ERROR";
    }

    return output;
}

static char * token_type_str(const TokenType type) {
    static char * output;

    switch(type) {
        // these are sorted by length because doing so makes building these easier in vscode
        // C+A+up or down at the end of the line allows me to type this stuff without annoying copy-pasting
        case TOK_MULTIPLICATION: output = "MULTIPLICATION"; break;
        case TOK_OTHERWISE: output = "OTHERWISE"; break;
        case TOK_ADDITION: output = "ADDITION"; break;
        case TOK_DIVISION: output = "DIVISION"; break;
        case TOK_MODULUS: output = "MODULUS"; break;
        case TOK_NUMBER: output = "NUMBER"; break;
        case TOK_MINUS: output = "MINUS"; break;
        // case TOK_RIGHT: output = "RIGHT"; break;
        // case TOK_LEFT: output = "LEFT"; break;
        default: output = "UNKNOWN TOKEN TYPE";
    }

    return output;
}
