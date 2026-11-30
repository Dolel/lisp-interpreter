#include <stdio.h>
#include "ErrorHandler.h"

pval pval_num(long x){
	pval v;
	v.type = PVAL_NUM;
	v.num = x;
	return v;
}

pval pval_err(int x){
	pval v;
	v.type = PVAL_ERR;
	v.err = x;
	return v;
}

void print_pval(pval v){
	switch(v.type){
		case PVAL_NUM: printf("%li\n", v.num); break;
		
		case PVAL_ERR:
			if (v.err == ZERO_DIV_ERR){
				printf("Error: Zero division error.\n");
			}
			if (v.err == NOT_A_NUM){
				printf("Error: Invalid number.\n");
			}
			if (v.err == NOT_AN_OP){
				printf("Error: Invalid operator.\n");
			}
		break;
	}
}