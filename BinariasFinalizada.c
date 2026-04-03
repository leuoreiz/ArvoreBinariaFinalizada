#include <stdlib.h>
#include <stdio.h>
int proximaMatricula = 1;
struct funcionario{
	int matricula;
	char nome[50];
	char cargo[50];
	float salario;
	struct funcionario *direita;
	struct funcionario *esquerda;
};
//criação da struct do funcionario com os parametros para criação e arvore.
	
struct funcionario* inserir(struct funcionario *raiz, struct funcionario *novoF) {
	if(raiz == NULL) {
		return novoF;
	}
	if(novoF->matricula < raiz->matricula) {
		raiz->esquerda = inserir(raiz->esquerda, novoF);		
	} 
	else {
		raiz->direita = inserir(raiz->direita, novoF);		
	}
	return raiz;
}
//struct - cria uma função para inserir um novo funcionario, com os parametros raiz(NO atual) e novoF(novo NO que deve ser inserido
//if(raiz == NULL) - verifica se a raiz atual está vazia, e caso esteja, adiciona o novo NO.
//if(novoF->matricula) verifica se o numero de matricula atual é menor que o numero da raiz atual, caso seja, chama ela mesma(inserir(raiz...) e passa ao filho da esquerda, faz novamente a recursividade até chegar ao NULL
//else verifica se o numero atual é maior ou igual a raiz atual, caso seja chama ela mesma(inserir(raiz...), passa ao filho da direita

struct funcionario* criarNo() {
	char resposta;
	printf("Deseja incluir um novo funcionario?\n S ou N");
	scanf(" %c", &resposta);
	if(resposta == 'S' || resposta == 's') {
		
	}else {
		printf("operação cancelada");
		return NULL;
	}
	struct funcionario *novo = malloc(sizeof(struct funcionario));
	if(novo == NULL) {
		printf("Erro de memoria\n");
		return NULL;
	}
	novo->matricula = proximaMatricula++;
	printf("Matricula gerada: %d \n", novo->matricula);
	printf("Qual o nome do novo funcionario?\n");
	scanf("%s", novo->nome);
	printf("Qual o cargo do novo funcionario?\n");
	scanf("%s", novo->cargo);
	printf("Qual o salario do novo funcionario?\n");
	scanf("%f", &novo->salario);
	
	novo->direita = NULL;
	novo->esquerda = NULL;
	
	return novo;
}
//if(resposta == S) verifica se gostaria de colocar um novo funcionario, caso não deseje, a operação é cancelada e retorna NULL
//Struct funcionario*novo - deixa alocado um lugar na memoria para que seja adicionado o novo usuario e suas informções, caso dê erro para alocar, retorna null.
//Aumenta o numero de matricula automaticamente para que seja uma chave primaria.
//return novo - retorna o no com todos os dados preenchidos para ser inserido na arvore

void listar(struct funcionario *raiz) {
	if(raiz == NULL) {
		return;
	}
	listar(raiz->esquerda);
	printf("Matricula: %d\n", raiz->matricula);
	printf("Nome do funcionario: %s\n", raiz->nome);
	printf("Cargo do funcionario: %s\n", raiz->cargo);
	printf("Salario do funcionario: R$%.2f\n", raiz->salario);
	printf("\n");
	listar(raiz->direita);
}
//void listar - função que percorre toda a arvore e imprime os dados de cada funcionario na tela
//if(raiz == NULL) - verifica se o no atual esta vazio, se estiver, para a recursividade
//listar(raiz->esquerda) - vai primeiro para o lado esquerdo da arvore (matriculas menores)
//depois imprime os dados do funcionario do no atual
//listar(raiz->direita) - depois vai para o lado direito (matriculas maiores)
//dessa forma os funcionarios aparecem sempre em ordem crescente de matricula

struct funcionario* buscar(struct funcionario *raiz, int matricula) {
	if(raiz == NULL) {
		return NULL;
	}
	if(matricula == raiz->matricula) {
		return raiz;
	}
	if(matricula < raiz->matricula) {
		return buscar(raiz->esquerda, matricula);
	}
	else {
		return buscar(raiz->direita, matricula);
	}
}

//sturct - busca a raiz do funcionario
// if(NULL) se a raiz estiver vazia, retorna null
//if(matricula==) se a matricula for igual a da raiz atual, retorna a raiz
//if(matricula<) se a matricula atual for menor que a matricula da raiz, move para esquerda
//else - se a matricula atual for maior, vai para direita


void atualizar(struct funcionario *raiz) {
	int matricula;
	printf("Digite a matricula do funcionario que deseja atualizar: ");
	scanf("%d", &matricula);
	
	struct funcionario *encontrado = buscar(raiz, matricula);
	
	if(encontrado == NULL) {
		printf("Funcionario nao encontrado!\n");
		return;
	}
	
	printf("Funcionario encontrado: %s\n", encontrado->nome);
	printf("Novo nome: ");
	scanf("%s", encontrado->nome);
	printf("Novo cargo: ");
	scanf("%s", encontrado->cargo);
	printf("Novo salario: ");
	scanf("%f", &encontrado->salario);
	
	printf("Dados atualizados com sucesso!\n");
}
//Usa a função Buscar para verificar a existencia da matricula procurada, caso não exista, retorna "Funcionario não encontrado" Caso encontre, troca as informações do funcionario

int main() {
	struct funcionario *raiz = NULL;
	int opcao = 0;
	while(opcao != 5) {
		printf("Digite a opção desejada\n1. Inserir funcionario\n2. Listar Funcionario\n3. Buscar funcionario\n4. Atualizar Funcionario\n5. Sair\n");
		scanf("%d", &opcao);
		if(opcao == 1) {
			struct funcionario *novo = criarNo();
			if(novo != NULL) {
				raiz = inserir(raiz, novo);
			}
		} else if(opcao == 2) {
			listar(raiz);
		} else if(opcao == 3) {
			int matricula;
			printf("Digite a matricula: ");
			scanf("%d", &matricula);
			struct funcionario *encontrado = buscar(raiz, matricula);
			if(encontrado != NULL) {
				printf("Nome: %s\nCargo: %s\nSalario: R$%.2f\n", encontrado->nome, encontrado->cargo, encontrado->salario);
			} else {
				printf("Funcionario nao encontrado!\n");
			}
		} else if(opcao == 4) {
			atualizar(raiz);
		} else if(opcao != 5) {
			printf("Opcao invalida!\n");
		}
	}
	return 0;
}
//struct funcionario *raiz - raiz da arvore, começa vazia e vai crescendo conforme funcionarios são inseridos

