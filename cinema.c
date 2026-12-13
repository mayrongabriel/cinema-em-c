#include <stdio.h>

#define FILAS 5
#define LUGARES 9

int menu(void);
void resetarmapa (char mapa[][LUGARES]);
void exibirmapa (char mapa[][LUGARES]);
void venda (char mapa[][LUGARES]);
void vendarapida (char mapa[][LUGARES]);
void cancelavenda (char mapa[][LUGARES]);
void manutencao (char mapa[][LUGARES]);
void relatorio (char mapa[][LUGARES]);
void finaliza (char mapa[][LUGARES]);

int main(void) {
    char mapa[FILAS][LUGARES];
    int opcao;
    resetarmapa(mapa);

    do {
        opcao = menu();

        switch (opcao) {
			case 1:
				exibirmapa(mapa);
				printf("\n");
				break;
			case 2:
				venda(mapa);
				break;
			case 3:
				vendarapida(mapa);
				break;
			case 4:
				cancelavenda(mapa);
				break;
			case 5:
				manutencao(mapa);
				break;
			case 6:
				relatorio(mapa);
				break;
			case 7:
				finaliza(mapa);
				break;
			default:
				printf("\nESCOLHA INVALIDA. TENTE NOVAMENTE.\n\n");
		}
	} while (opcao != 0);

	return 0;
}

int menu(void) {
    int escolha;

    printf("1. Exibir mapa da sala\n");
    printf("2. Vender poltrona escolhida\n");
    printf("3. Venda rapida (primeira poltrona livre)\n");
    printf("4. Cancelar venda\n");
    printf("5. Marcar / liberar manutencao\n");
    printf("6. Relatorio\n");
    printf("7. Registrar final\n");
    printf("0. Sair\n");

    scanf("%d", &escolha);

    return escolha;
}

void resetarmapa (char mapa[][LUGARES]) {
    int i, j;

	for (i = 0; i < FILAS; i++) {
        for (j = 0; j < LUGARES; j++) {
            mapa[i][j] = 'L';
        }
    }

    mapa[0][6] = 'M';
    mapa[2][1] = 'M';
    mapa[4][7] = 'M';
}

void exibirmapa (char mapa[][LUGARES]) {
	int i, j;

    printf("\n===== T E L A ======\n   ");

    for (i = 0; i < LUGARES; i++){
        printf("%d ", i + 1);
    }
	printf("\n");

    for (i = 0; i < FILAS; i++) {
        printf("%c: ", 'A' + i);
        for (j = 0; j < LUGARES; j++) {
            printf("%c ", mapa[i][j]);
        }
    printf("\n");
    }
    printf("\nL = Livre\n");
	printf("X = Ocupado\n");
	printf("M = Manuntencao\n");
	printf("====================\n");
}

void venda (char mapa[][LUGARES]) {
	char a, a2;
	int b;
	exibirmapa(mapa);
	printf("==== V E N D A =====\n");
	printf("====================\n");

	while (1) {
		printf("FILEIRA [A-%c]: ", 'A' + FILAS - 1);
		scanf(" %c", &a);

		if (a >= 'a' && a <= 'a' + FILAS - 1) {
			a2 = a - 'a' + 'A';
			a = a - 'a';
			break;
		}

		if (a >= 'A' && a <= 'A' + FILAS - 1) {
			a2 = a;
			a = a - 'A';
			break;
		}

		printf("============================\n");
		printf("Fileira invalida!\n");
		printf("============================\n");
	}

	while (1) {
		printf("COLUNA [1-%d]: ", LUGARES);
		scanf("%d", &b);
		if (b >= 1 && b <= LUGARES) {
			b--;
			break;
		}
		printf("============================\n");
		printf("Coluna invalida!\n");
		printf("============================\n");		
	}

	switch (mapa[a][b]) {
		case 'L':
			mapa[a][b] = 'X';
			printf("============================\n");
			printf("Cadeira [%c][%d] vendida com sucesso!\n", a2, b + 1);
			printf("============================\n\n");
			break;
		case 'X':
			printf("============================\n");
			printf("Cadeira ocupada!\n");
			printf("============================\n\n");
			break;
		case 'M':
			printf("============================\n");
			printf("Cadeira em manuntencao!\n");
			printf("============================\n\n");
			break;
	}
}

void vendarapida (char mapa[][LUGARES]) {
	int i, j, vendido = 0;

	for (i = 0; i < FILAS && vendido != 1; i++) {
		for (j = 0; j < LUGARES; j++) {
			if (mapa[i][j] == 'L') {
				mapa[i][j] = 'X';
				vendido = 1;
				break;
			}
		}
	}

	if (vendido) {
		printf("\n==========================\n");
		printf("VENDA RAPIDA CONCLUIDA\n");
		printf("CADEIRA RESERVADA: [%c][%d]\n", 'A' + i - 1, j + 1);
		printf("==========================\n\n");
	} else {
		printf("\n==========================\n");
		printf("NENHUMA CADEIRA DISPONIVEL!\n");
		printf("==========================\n\n");
	}
}

void cancelavenda (char mapa[][LUGARES]) {
char a, a2;
	int b;
	exibirmapa(mapa);
	printf("==== V E N D A =====\n");
	printf("====================\n");

	while (1) {
		printf("FILEIRA [A-%c]: ", 'A' + FILAS - 1);
		scanf(" %c", &a);

		if (a >= 'a' && a <= 'a' + FILAS - 1) {
			a2 = a - 'a' + 'A';
			a = a - 'a';
			break;
		}

		if (a >= 'A' && a <= 'A' + FILAS - 1) {
			a2 = a;
			a = a - 'A';
			break;
		}

		printf("============================\n");
		printf("Fileira invalida!\n");
		printf("============================\n");
	}

	while (1) {
		printf("COLUNA [1-%d]: ", LUGARES);
		scanf("%d", &b);
		if (b >= 1 && b <= LUGARES) {
			b--;
			break;
		}
		printf("============================\n");
		printf("Coluna invalida!\n");
		printf("============================\n");		
	}

	switch (mapa[a][b]) {
		case 'L':
			printf("============================\n");
			printf("Essa cadeira nao foi vendida ainda!\n");
			printf("============================\n\n");
			break;
		case 'X':
			mapa[a][b] = 'L';
			printf("============================\n");
			printf("Cadeira [%c][%d] cancelada!\n", a2, b + 1);
			printf("============================\n\n");
			break;
		case 'M':
			printf("============================\n");
			printf("Cadeira em manuntencao!\n");
			printf("============================\n\n");
			break;
	}
}

void manutencao (char mapa[][LUGARES]) {
	char a, a2;
	int b;
	exibirmapa(mapa);
	printf("=M A N U T E N C A O\n");
	printf("====================\n");

	while (1) {
		printf("FILEIRA [A-%c]: ", 'A' + FILAS - 1);
		scanf(" %c", &a);

		if (a >= 'a' && a <= 'a' + FILAS - 1) {
			a2 = a - 'a' + 'A';
			a = a - 'a';
			break;
		}

		if (a >= 'A' && a <= 'A' + FILAS - 1) {
			a2 = a;
			a = a - 'A';
			break;
		}

		printf("============================\n");
		printf("Fileira invalida!\n");
		printf("============================\n");
	}

	while (1) {
		printf("COLUNA [1-%d]: ", LUGARES);
		scanf("%d", &b);
		if (b >= 1 && b <= LUGARES) {
			b--;
			break;
		}
		printf("============================\n");
		printf("Coluna invalida!\n");
		printf("============================\n");		
	}

	switch (mapa[a][b]) {
		case 'L':
			mapa[a][b] = 'M';
			printf("============================\n");
			printf("Cadeira [%c][%d] agora esta em manuntencao!\n", a2, b + 1);
			printf("============================\n\n");
			break;
		case 'X':
			mapa[a][b] = 'M';
			printf("============================\n");
			printf("Esta cadeira esta ocupada!\n");
			printf("============================\n\n");
			break;
		case 'M':
			printf("============================\n");
			printf("Cadeira [%c][%d] liberada!\n", a2, b + 1);
			printf("============================\n\n");
			break;
	}
}

void relatorio (char mapa[][LUGARES]) {
	int i, j, qtd_ocupada = 0, qtd_livre = 0, qtd_manutencao = 0;
	
	int livre_fila[FILAS];
	for (i = 0; i < FILAS; i++)
		livre_fila[i] = 0;

	for (i = 0; i < FILAS; i++) {
		for (j = 0; j < LUGARES; j++) {
			if (mapa[i][j] == 'X')
				qtd_ocupada++;
			if (mapa[i][j] == 'L') {
				qtd_livre++;
				livre_fila[i]++;
			}
			if (mapa[i][j] == 'M')
				qtd_manutencao++;
		}
	}
	int ocupacao = qtd_livre - qtd_manutencao;

	int maior = 0;
	for (i = 1; i < FILAS; i++) {
		if (livre_fila[i] > livre_fila[maior])
			maior = i;
	}

	exibirmapa(mapa);
	printf("=R E L A T O R I O =\n");
	printf("====================\n");
	printf("Poltronas ocupadas: %d\n", qtd_ocupada);
	printf("Poltronas livres: %d\n", qtd_livre);
	printf("Poltronas em manutencao: %d\n", qtd_manutencao);
	printf("Taxa de ocupacao: %d\n", ocupacao);
	for (i = 0; i < FILAS; i++) {
		printf("Poltronas livres na fila %c: %d\n", 'A' + i, livre_fila[i]);
	}
	printf("Fileira com mais poltronas livres: fila %c\n", 'A' + maior);
	printf("====================\n\n");
}

void finaliza (char mapa[][LUGARES]) {
	char escolha;

	while (1) {
		printf("Tem certeza que deseja finalizar? [y/n] ");
		scanf(" %c", &escolha);

		if (escolha == 'y' || escolha == 'Y' || escolha == 'n' || escolha == 'N')
			break;
	}

	if (escolha == 'y' || escolha == 'Y') {
		resetarmapa(mapa);
		exibirmapa(mapa);
		printf("=R E I N I C I A D O\n");
		printf("====================\n");
	}
}