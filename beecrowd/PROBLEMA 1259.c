#include <stdio.h>
#include <stdlib.h>

/*
beecrowd | 1259
Even and Odd
By Neilor Tonin, URI  Brazil

Timelimit: 1
Considering the input of non-negative integer values, sort these numbers according to the following criteria: First the even in ascending order followed by the odd in descending order.

Input
The first line of input contains a positive integer number N (1 < N <= 105). This is the number of following input lines. The next N lines contain, each one, a integer non-negative number.

Output
Print all numbers according to the explanation presented above. Each number must be printed in one line as shown below.

*/

//FOI EMPREGADO O TAD LISTA ENCADEADA DINAMICA E ORDENADA COM INSERÇÃO EM ORDEM CRESCENTE E DESCRESCENTE

typedef struct nodo{
	struct nodo * next;
	int inf;
} NODO;

typedef NODO * LISTA;

void cria_lista(LISTA *l){
	*l = NULL;
}

int tam(LISTA l){
	int cont;
	for(cont=0; l!=NULL;cont++)
	l = l->next;
	return cont;
}

void ins_ord(LISTA *l, int val ){
	NODO *novo;
	novo = (NODO*) malloc (sizeof(NODO));
	if(!novo){
		printf("MEMORIA INSUFICIENTE"); exit(1);
	}
	novo->inf = val;
	if(*l==NULL || val<(*l)->inf){
		novo->next = *l;
		*l = novo;
	} else {
		NODO *aux;
		for(aux=*l; aux->next!= NULL && val>(aux->next)->inf;aux=aux->next);
		novo->next = aux->next;
		aux->next= novo;
	}
}

void ins_inv(LISTA *l, int val){
	NODO *novo;
	novo = (NODO*) malloc (sizeof(NODO));
	if(!novo){
		printf("MEMORIA INSUFICIENTE\n"); exit(1);
	}
	novo->inf = val;
	if(*l==NULL || val>(*l)->inf){
		novo->next = *l;
		*l = novo;
	} else {
		NODO *aux;
		for(aux=*l; aux->next!= NULL && val<(aux->next)->inf;aux=aux->next);
		novo->next = aux->next;
		aux->next= novo;
	}
}

void ins_fim(LISTA *l, int val){
		NODO *novo;
	novo = (NODO*) malloc (sizeof(NODO));
	if(!novo){
		printf("MEMORIA INSUFICIENTE\n"); exit(1);
	}
	novo->inf = val;

		NODO *aux;
		for(aux = *l; aux->next!= NULL; aux=aux->next);
		novo->next = NULL;
		aux->next= novo;
	}

void destruir(LISTA l){
	LISTA aux;
	while(l){
		aux = l;
		l= l->next;
		free(aux);
	}
}

void concatena(LISTA *l1, LISTA *l2) {
    int aux;

    LISTA temp = *l2;
    while (temp) {
        aux = temp->inf;
        temp = temp->next;
        ins_fim(l1, aux);
    }
    destruir(*l2);
}

void print(LISTA l){

	while (l){
		printf("%d\n" , l->inf);
		l = l->next;
	}
}

int main(){
	
	int N, input;
	LISTA *lp, *li;
	
	cria_lista(&lp);
	cria_lista(&li);
	
	printf("insira o numero de inputs:\n");
	scanf("%d", &N);
	
	while(N>0){
		printf("insira um numero: inteiro nao negativo:\n");
		scanf("%d" , &input);
		if(input%2==0){
			ins_ord(&lp, input);
		} else {
			ins_inv(&li, input);
		}
		N--;
	}
		concatena(&lp, &li);
		
		printf("\n");
		print(lp);
		
		destruir(lp);
	}
	
	
	
	
	
	
	
	
	
	
	
	
	

