enum {PVAL_ERR, PVAL_NUM};
enum {ZERO_DIV_ERR, NOT_A_NUM, NOT_AN_OP};


typedef struct{
	int type; 
	long num;
	int err;
} pval;


pval pval_num(long x);
pval pval_err(int x);

void print_pval(pval v);