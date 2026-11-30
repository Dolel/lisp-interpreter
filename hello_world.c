#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "mpc.h"
#include "ErrorHandler.h"
#include <editline/readline.h>



mpc_parser_t* setup_parsing(){
	mpc_parser_t* number = mpc_new("number");
	mpc_parser_t* operator = mpc_new("operator");
	mpc_parser_t* expression = mpc_new("expression");
	mpc_parser_t* program = mpc_new("program");

	mpca_lang(MPCA_LANG_DEFAULT,
	"																\
		number : /-?[0-9]+/; 										\
		operator : '+' | '-' | '*' | '/'; 							\
		expression : <number> | '(' <operator> <expression>+ ')';   \
		program : /^/ <operator> <expression>+ /$/; 				\
	",
	number, operator, expression, program, NULL);
	
	return program;
}

pval process_operation(pval x, pval y, char* op){
	if (x.type == PVAL_ERR) {return x;}
	if (y.type == PVAL_ERR) {return y;}

	if (strcmp(op, "+") == 0) {return pval_num(x.num+y.num);}
	if (strcmp(op, "-") == 0) {return pval_num(x.num-y.num);}
	if (strcmp(op, "*") == 0) {return pval_num(x.num*y.num);}
	if (strcmp(op, "/") == 0) {return y.num == 0 ? pval_err(ZERO_DIV_ERR) : pval_num(x.num/y.num);}
	return pval_err(NOT_AN_OP);
}

pval get_num_rec(mpc_ast_t* tree){
	
	if (strstr(tree->tag, "number")){
		errno = 0;
		long x = strtol(tree->contents, NULL, 10);
		return errno != ERANGE ? pval_num(x) : pval_err(NOT_A_NUM);
	}
	
	char* op = tree->children[1]->contents;
	pval x = get_num_rec(tree->children[2]);
	
	int i = 3;
	
	while (strstr(tree->children[i]->tag, "expression")){
		if (x.type == PVAL_ERR) {return x;}
		x = process_operation(x, get_num_rec(tree->children[i]), op);
		i++;
	}
	
	return x;
}


static char buffer[2048];

int main(int argc, char** argv) {
	
	mpc_parser_t* p = setup_parsing();

	puts("Program Version 0.1");
	puts("Press Ctrl+c to Exit\n");

	while (1) {
		char* input = readline("program> ");
		add_history(input);

		mpc_result_t r;

		if (mpc_parse("<stdin>", input, p, &r)) {
			pval result;
			result = get_num_rec(r.output);
			print_pval(result);
			mpc_ast_delete(r.output);
		} else {
			mpc_err_print(r.error);
			mpc_err_delete(r.error);
		}

		free(input);
	}

	return 0;
}