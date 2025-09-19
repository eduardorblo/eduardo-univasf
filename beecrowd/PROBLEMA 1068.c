#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*

beecrowd | 1068
Parenthesis Balance I
By Neilor Tonin, URI  Brazil

Timelimit: 1
Considering an expression with parenthesis, print a message informing if the among of parenthesis is correct or incorrect, without considering the rest of the expression. Example:


a+(b*c)-2-a        is correct
(a+b*(2-c)-2+a)*2  is correct
when

(a*b-(2+c)         is incorrect
2*(3-a))           is incorrect
)3+b*(2-c)(        is incorrect

Resuming, all closing parenthesis must have an open parenthesis and it's not possible a closing parenthesis without a previous open parenthesis, and the quantity of closing and open parenthesis must be the same.

Input
The input file contains N expressions (1 <= N <= 10000), each one with up to 1000 characters. 

Output
The output must be correct or incorrect for each test case according with above rules.
*/

//FOI EMPREGADO O TAD PILHA ENCADEADA DINAMICA


typedef struct nodo{
	char inf;
	struct nodo* next;
} NODO;

typedef NODO * PILHA;

void cria(PILHA *p){
	*p = NULL;
}

int eh_vazia(PILHA p){
	return (!p);
}

void push (PILHA *p, char val){
	NODO *novo;
	novo = (NODO*) malloc (sizeof(NODO));
	if(!novo){
		printf("erro de alocacao\n"); exit(1);
	}
	novo->inf = val;
	novo->next = *p;
	*p = novo;
}

	void destruir(PILHA p){
		PILHA aux;
		while(p){
			aux = p;
			p = p->next;
			free(aux);
		}
		
	}
	char top_pop(PILHA *p){
		if(!(*p)){
			printf("consulta em pilha vazia\n"); exit(3);
		}
		else {
			int v = (*p)->inf;
			NODO * aux = *p;
			*p = (*p)->next;
			free(aux);
			return(v);
		}
	}
	
	int verifica_paranteses(PILHA p, char *expressao) {
	int i;
	
    for (i = 0; i < strlen(expressao); i++) {
        if (expressao[i] == '(') {
            push(&p, '(');
        } else if (expressao[i] == ')') {
            if (eh_vazia(p) || top_pop(&p) != '(') {
                destruir(p);
                return 1;
            }
        }
    }
    if (eh_vazia(p)) {
        destruir(p);
        return 0;
    } else {
        destruir(p);
        return 1;
    }
}
	int main() {
		PILHA *p;
    char expressao[1001];



    printf("Digite uma expressao com parênteses: ");
    fgets(expressao, sizeof(expressao), stdin);
    expressao[strcspn(expressao, "\n")] = '\0'; 
	
	cria(&p);
	if(verifica_paranteses( p, expressao)){
		printf("expressao errada!\n");
	} else {
		printf("expressao correta!\n");
	}

    return 0;
}
