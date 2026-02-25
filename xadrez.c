#include <stdio.h>
#include <stdlib.h>   // abs()
#include <ctype.h>    // toupper()

#define TAM 8

// ---------- Funções auxiliares ----------
int dentro_tabuleiro(int l, int c) {
    return (l >= 0 && l < TAM && c >= 0 && c < TAM);
}

void inicializar_tabuleiro(char tab[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            tab[i][j] = '.';
        }
    }
}

void mostrar_tabuleiro(char tab[TAM][TAM]) {
    printf("\n   ");
    for (int c = 0; c < TAM; c++) printf("%d ", c);
    printf("\n");

    for (int l = 0; l < TAM; l++) {
        printf("%d  ", l);
        for (int c = 0; c < TAM; c++) {
            printf("%c ", tab[l][c]);
        }
        printf("\n");
    }
    printf("\n");
}

// Verifica se o caminho entre (li,ci) -> (lf,cf) está livre, para peças que deslizam.
// stepL e stepC indicam a direção do movimento (ex: rook: (1,0), bishop: (1,1) etc.)
int caminho_livre(char tab[TAM][TAM], int li, int ci, int lf, int cf, int stepL, int stepC) {
    int l = li + stepL;
    int c = ci + stepC;

    while (l != lf || c != cf) {
        if (tab[l][c] != '.') return 0; // tem algo no caminho
        l += stepL;
        c += stepC;
    }
    return 1;
}

// ---------- Funções de validação por peça ----------
int movimento_torre(char tab[TAM][TAM], int li, int ci, int lf, int cf) {
    if (li == lf && ci == cf) return 0;

    if (li == lf) { // movimento horizontal
        int stepC = (cf > ci) ? 1 : -1;
        return caminho_livre(tab, li, ci, lf, cf, 0, stepC);
    }

    if (ci == cf) { // movimento vertical
        int stepL = (lf > li) ? 1 : -1;
        return caminho_livre(tab, li, ci, lf, cf, stepL, 0);
    }

    return 0;
}

int movimento_bispo(char tab[TAM][TAM], int li, int ci, int lf, int cf) {
    int dL = lf - li;
    int dC = cf - ci;

    if (dL == 0 && dC == 0) return 0;

    if (abs(dL) == abs(dC)) {
        int stepL = (dL > 0) ? 1 : -1;
        int stepC = (dC > 0) ? 1 : -1;
        return caminho_livre(tab, li, ci, lf, cf, stepL, stepC);
    }
    return 0;
}

int movimento_rainha(char tab[TAM][TAM], int li, int ci, int lf, int cf) {
    // Rainha = Torre OU Bispo
    if (movimento_torre(tab, li, ci, lf, cf)) return 1;
    if (movimento_bispo(tab, li, ci, lf, cf)) return 1;
    return 0;
}

int movimento_rei(int li, int ci, int lf, int cf) {
    int dL = abs(lf - li);
    int dC = abs(cf - ci);

    if (dL == 0 && dC == 0) return 0;

    // Rei anda 1 casa em qualquer direção
    return (dL <= 1 && dC <= 1);
}

int movimento_cavalo(int li, int ci, int lf, int cf) {
    int dL = abs(lf - li);
    int dC = abs(cf - ci);

    // "L": 2 e 1
    return ( (dL == 2 && dC == 1) || (dL == 1 && dC == 2) );
}

int movimento_peao(char tab[TAM][TAM], int li, int ci, int lf, int cf, char cor) {
    // cor: 'B' branco ou 'P' preto
    // Convenção do tabuleiro:
    // linha 0 = topo; linha 7 = baixo
    // Branco sobe (linha diminui), Preto desce (linha aumenta)
    int dir = (cor == 'B') ? -1 : 1;

    int dL = lf - li;
    int dC = cf - ci;

    if (dL == 0 && dC == 0) return 0;

    // Movimento para frente (mesma coluna)
    if (dC == 0) {
        // 1 passo
        if (dL == dir) {
            // precisa estar vazio na casa destino
            return (tab[lf][cf] == '.');
        }

        // 2 passos (somente na posição inicial do peão)
        int linha_inicial = (cor == 'B') ? 6 : 1;
        if (li == linha_inicial && dL == 2 * dir) {
            // precisa estar vazio no meio e no destino
            int meioL = li + dir;
            if (tab[meioL][ci] == '.' && tab[lf][cf] == '.') return 1;
        }
        return 0;
    }

    // Captura diagonal (1 casa na diagonal)
    // Como o tabuleiro está vazio, não dá pra confirmar se tem peça adversária.
    // Aqui vamos aceitar o movimento "como captura válida" SE tivesse uma peça.
    if (abs(dC) == 1 && dL == dir) {
        return 1;
    }

    return 0;
}

// ---------- Programa principal ----------
int main() {
    char tab[TAM][TAM];
    inicializar_tabuleiro(tab);

    int opcao;
    int li, ci, lf, cf;
    char corPeao = 'B'; // padrão, caso escolha peão vamos perguntar

    printf("=== MOVIMENTACAO DE PECAS DE XADREZ (8x8) ===\n");
    printf("Coordenadas: linha e coluna de 0 a 7\n\n");

    mostrar_tabuleiro(tab);

    printf("Escolha a peca para mover:\n");
    printf("1 - Torre\n");
    printf("2 - Bispo\n");
    printf("3 - Rainha\n");
    printf("4 - Rei\n");
    printf("5 - Cavalo\n");
    printf("6 - Peao\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    // Se for peão, precisamos da cor para saber a direção
    if (opcao == 6) {
        printf("Cor do peao (B = Branco, P = Preto): ");
        scanf(" %c", &corPeao);          // espaço antes do %c para ignorar Enter
        corPeao = (char)toupper(corPeao);
        if (corPeao != 'B' && corPeao != 'P') {
            printf("Cor invalida! Use B ou P.\n");
            return 0;
        }
    }

    printf("\nLinha inicial (0..7): ");
    scanf("%d", &li);
    printf("Coluna inicial (0..7): ");
    scanf("%d", &ci);

    printf("Linha final (0..7): ");
    scanf("%d", &lf);
    printf("Coluna final (0..7): ");
    scanf("%d", &cf);

    // 1) Validar limites
    if (!dentro_tabuleiro(li, ci) || !dentro_tabuleiro(lf, cf)) {
        printf("\nERRO: Posicao fora do tabuleiro!\n");
        return 0;
    }

    // Coloca a peça na posição inicial (tabuleiro vazio, só pra visualizar)
    // Usamos letras comuns: T B Q K C P
    char pecaChar = '?';
    switch (opcao) {
        case 1: pecaChar = 'T'; break; // Torre
        case 2: pecaChar = 'B'; break; // Bispo
        case 3: pecaChar = 'Q'; break; // Rainha
        case 4: pecaChar = 'K'; break; // Rei
        case 5: pecaChar = 'C'; break; // Cavalo
        case 6: pecaChar = 'P'; break; // Peão
        default:
            printf("\nERRO: Opcao de peca invalida!\n");
            return 0;
    }

    tab[li][ci] = pecaChar;

    // 2) Validar movimento conforme regras
    int valido = 0;

    switch (opcao) {
        case 1: // Torre
            valido = movimento_torre(tab, li, ci, lf, cf);
            break;

        case 2: // Bispo
            valido = movimento_bispo(tab, li, ci, lf, cf);
            break;

        case 3: // Rainha
            valido = movimento_rainha(tab, li, ci, lf, cf);
            break;

        case 4: // Rei
            valido = movimento_rei(li, ci, lf, cf);
            break;

        case 5: // Cavalo
            valido = movimento_cavalo(li, ci, lf, cf);
            break;

        case 6: // Peão
            valido = movimento_peao(tab, li, ci, lf, cf, corPeao);
            break;
    }

    if (valido) {
        // Atualiza tabuleiro para mostrar a movimentação
        tab[li][ci] = '.';
        tab[lf][cf] = pecaChar;

        printf("\nMovimento VALIDO!\n");
        mostrar_tabuleiro(tab);

        if (opcao == 6) {
            printf("Obs: Captura diagonal do peao foi aceita como regra, mas este trabalho nao controla pecas adversarias.\n");
        }
    } else {
        printf("\nMovimento INVALIDO!\n");
        mostrar_tabuleiro(tab);
    }

    return 0;
}
