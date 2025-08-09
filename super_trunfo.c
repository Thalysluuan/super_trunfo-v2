#include <stdio.h>
#include <string.h>

// Definição da estrutura da carta
typedef struct {
    char estado[3];
    char codigo[4];
    char nome[50];
    unsigned long populacao;
    float area;
    float pib; // em bilhões
    int pontos_turisticos;
    float densidade_pop;    // calculada
    float pib_per_capita;   // calculado
} Carta;

// Função para calcular densidade populacional e PIB per capita
void calculaValores(Carta *c) {
    c->densidade_pop = (float)c->populacao / c->area;
    c->pib_per_capita = (c->pib * 1e9) / c->populacao; // PIB em reais dividido por população
}

// Exibe o menu filtrando a opção já escolhida (para não repetir)
void exibeMenu(int opcaoExcluida) {
    printf("Escolha um atributo para comparar:\n");
    if (opcaoExcluida != 1) printf("1 - População\n");
    if (opcaoExcluida != 2) printf("2 - Área\n");
    if (opcaoExcluida != 3) printf("3 - PIB\n");
    if (opcaoExcluida != 4) printf("4 - Pontos Turísticos\n");
    if (opcaoExcluida != 5) printf("5 - Densidade Populacional\n");
    printf("Opção: ");
}

// Retorna o nome do atributo baseado na opção
const char* nomeAtributo(int opcao) {
    switch(opcao) {
        case 1: return "População";
        case 2: return "Área";
        case 3: return "PIB";
        case 4: return "Pontos Turísticos";
        case 5: return "Densidade Populacional";
        default: return "Inválido";
    }
}

// Retorna o valor do atributo da carta escolhido
float valorAtributo(Carta c, int opcao) {
    switch(opcao) {
        case 1: return (float)c.populacao;
        case 2: return c.area;
        case 3: return c.pib;
        case 4: return (float)c.pontos_turisticos;
        case 5: return c.densidade_pop;
        default: return -1.0f;
    }
}

// Compara dois valores com regra especial para densidade populacional
// Retorna 1 se carta1 vence, 2 se carta2 vence, 0 se empate
int comparaAtributos(float val1, float val2, int atributo) {
    if (val1 == val2) return 0; // empate
    if (atributo == 5) // densidade: menor vence
        return (val1 < val2) ? 1 : 2;
    else // maior vence para os demais
        return (val1 > val2) ? 1 : 2;
}

int main() {
    // Cartas pré-definidas
    Carta carta1 = {"A", "A01", "São Paulo", 12325000, 1521.11f, 699.28f, 50};
    Carta carta2 = {"B", "B02", "Rio de Janeiro", 6748000, 1200.25f, 300.50f, 30};
    
    // Calcula valores derivados
    calculaValores(&carta1);
    calculaValores(&carta2);
    
    int escolha1 = 0, escolha2 = 0;
    
    // Escolha do primeiro atributo
    do {
        exibeMenu(0);
        scanf("%d", &escolha1);
        if (escolha1 < 1 || escolha1 > 5)
            printf("Opção inválida! Tente novamente.\n");
    } while (escolha1 < 1 || escolha1 > 5);
    
    // Escolha do segundo atributo (diferente do primeiro)
    do {
        exibeMenu(escolha1);
        scanf("%d", &escolha2);
        if (escolha2 < 1 || escolha2 > 5)
            printf("Opção inválida! Tente novamente.\n");
        else if (escolha2 == escolha1)
            printf("Você já escolheu esse atributo. Escolha outro.\n");
    } while (escolha2 < 1 || escolha2 > 5 || escolha2 == escolha1);
    
    // Obtendo valores dos atributos
    float val1_attr1 = valorAtributo(carta1, escolha1);
    float val2_attr1 = valorAtributo(carta2, escolha1);
    
    float val1_attr2 = valorAtributo(carta1, escolha2);
    float val2_attr2 = valorAtributo(carta2, escolha2);
    
    // Comparações
    int vencedor_attr1 = comparaAtributos(val1_attr1, val2_attr1, escolha1);
    int vencedor_attr2 = comparaAtributos(val1_attr2, val2_attr2, escolha2);
    
    // Soma dos valores para decisão final (sempre soma valores brutos)
    float soma_carta1 = val1_attr1 + val1_attr2;
    float soma_carta2 = val2_attr1 + val2_attr2;
    
    // Decide vencedor final ou empate
    int vencedor_final = (soma_carta1 == soma_carta2) ? 0 : (soma_carta1 > soma_carta2 ? 1 : 2);
    
    // Exibe resultados
    printf("\nComparação entre %s e %s\n\n", carta1.nome, carta2.nome);
    
    printf("Atributo 1: %s\n", nomeAtributo(escolha1));
    printf("Carta 1 - %s: %.2f\n", carta1.nome, val1_attr1);
    printf("Carta 2 - %s: %.2f\n", carta2.nome, val2_attr1);
    printf("Resultado: %s\n\n", 
           vencedor_attr1 == 0 ? "Empate!" : (vencedor_attr1 == 1 ? "Carta 1 venceu!" : "Carta 2 venceu!"));
    
    printf("Atributo 2: %s\n", nomeAtributo(escolha2));
    printf("Carta 1 - %s: %.2f\n", carta1.nome, val1_attr2);
    printf("Carta 2 - %s: %.2f\n", carta2.nome, val2_attr2);
    printf("Resultado: %s\n\n", 
           vencedor_attr2 == 0 ? "Empate!" : (vencedor_attr2 == 1 ? "Carta 1 venceu!" : "Carta 2 venceu!"));
    
    printf("Soma dos atributos:\n");
    printf("Carta 1 - %s: %.2f\n", carta1.nome, soma_carta1);
    printf("Carta 2 - %s: %.2f\n", carta2.nome, soma_carta2);
    
    if (vencedor_final == 0)
        printf("\nResultado final: Empate!\n");
    else
        printf("\nResultado final: Carta %d venceu a rodada!\n", vencedor_final);
    
    return 0;
}

