#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
// Definição do alfabeto e operadores
#define ALFABETO   "ABCDEFGHIJKLMNOPQRSTUVWXYZ01"
#define PARENTESIS "()"
#define MAX 256

	typedef struct nodo {
		char inf;
		struct nodo * next;
	} NODO;

	typedef NODO * PILHA;
	
	void create (PILHA *p){
		*p = NULL;
	}
	
	int eh_vazia (PILHA p){
		return (!p);
	}
	
	void push (PILHA *p, char c){
		NODO *novo;
		novo = (NODO*) malloc (sizeof(NODO));
		if (!novo){
			printf ("\nMemória insuficente.");
			exit(1);
		}
		novo->inf = c;
		novo->next = *p;
		*p = novo;
	}
	
	char top (PILHA p){
		if (!p){
			printf("\nConsulta em pilha vazia");
			exit(2);
		}
		return (p->inf);
	}
	
	void pop (PILHA *p){
		if(!(*p)){
			printf("\nRetirada em pilha vazia!");
			exit(3);
		}
		else {
			NODO *aux = *p;
			*p = (*p)->next;
			free(aux);
		}
	}
	
	// Verificação de caracteres
	
	int eh_operando(char c) { 
		return strchr(ALFABETO, c) != NULL; 
	}
	
	int tamanho_operador(char *str, int i) { 
		if(str[i] == '~') return 0;
	    if(str[i]=='^' || str[i]=='v') return 1;
	    if (strncmp(&str[i], "->", 2) == 0) return 2;
	    if (strncmp(&str[i], "<->", 3) == 0) return 3;
	    return 0;
	}
	
	int eh_unario(char *str, int i) { 
		return str[i]=='~'; 
	}
	
	int eh_binario(char *str, int i) {
	    // verifica se começa um operador binário 
	    int t = tamanho_operador(str, i); // lida com operadores de dois ou três dígitos como um dígito
	    return (t == 2 || t == 3 || str[i] == '^' || str[i] == 'v');
	}



// VERIFICAÇÃO FBF 
	int eh_FBF(char *str) {
	PILHA p;
	create(&p);

    int i = 0;
    int anterior_eh_operador = 1; // valida variável ou negação ou parenteses de abertura
    int anterior_eh_variavel = 0;

    while(str[i]!='\0') {
    	
        if(str[i]==' ') {
		i++; 
		continue;
	}

        if(str[i]=='(') {
            push(&p,'(');
            if(anterior_eh_variavel) return 0; // invalida parenteses após variavel
            anterior_eh_operador = 1;
        }
        else if(str[i]==')') {
            if(eh_vazia(p) || top(p)!='(') return 0;
            pop(&p);
            if(!anterior_eh_variavel) return 0; // invalida parenteses após operador
            anterior_eh_variavel = 1;
            anterior_eh_operador = 0;
        }
        else if(eh_operando(str[i])) {
            if(anterior_eh_variavel) return 0; // invalida variáveis seguidas
            anterior_eh_variavel = 1;
            anterior_eh_operador = 0;
        }
        else if(eh_unario(str,i)) {
            if(!anterior_eh_operador) return 0; // valida ~ após operador ou parenteses de abertura
            anterior_eh_operador = 1;
            anterior_eh_variavel = 0;
        }
        else if(eh_binario(str,i)) {
            if(anterior_eh_operador) return 0; // invalida dois operadores seguidos 
            anterior_eh_operador = 1;
            anterior_eh_variavel = 0;
        }
        else return 0; // caractere inválido
	// Determina em quais casos pular caracteres (operadores de dois digitos ou mais digitos)
	int salto = tamanho_operador(str, i);
	if (salto > 0) i += salto; else i++;                 
		
    }
	
    return eh_vazia(p) && !anterior_eh_operador;
	}

	int main() {
	    char expr[MAX];
	
	    printf("Verificador de Formula Bem Formada (FBF)\n");
	    printf("Digite 'sair' para encerrar o programa.\n\n");
	
	    while (1) {
	        printf("Digite a expressao: ");
	        if (!fgets(expr, sizeof(expr), stdin)) break;
	
	        // remove \n do final
	        expr[strcspn(expr, "\n")] = '\0';
	
	        if (strcmp(expr, "sair") == 0) {
	            printf("Programa Encerrado\n");
	            break;
	        }
	
	        if (eh_FBF(expr)) {
	            printf("Expressao BEM formada!\n\n");
	        } else {
	            printf("Expressao MAL FORMADA.\n\n");
	        }
	    }
	    return 0;
	}
	








