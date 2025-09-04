#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#define strcasecmp stricmp
#else
#include <strings.h>
#endif

//--------------------------------------------------------------------
// 1. DEFINIÇÃO DE ESTRUTURAS E TIPOS
//--------------------------------------------------------------------

typedef enum { NOTICIAS, ESPORTE, ENTRETENIMENTO } TipoCategoria;

typedef struct {
    int hora;
    int minuto;
} Horario;

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct {
    char nome_stream[100];
    Data inicio;
    Data fim;
} StreamTrabalhada;

typedef struct Programa {
    char nome[100];
    char periodicidade[50];
    int tempo_minutos;
    Horario horario_inicio;
    char tipo_transmissao[20];
    char nome_apresentador[100];
    struct Programa *esq, *dir;
} Programa;

typedef struct Categoria {
    TipoCategoria tipo;
    char nome[100];
    Programa *arvore_programas;
    struct Categoria *esq, *dir;
} Categoria;

typedef struct Stream {
    char nome[100];
    char site[100];
    Categoria *arvore_categorias;
    struct Stream *esq, *dir;
} Stream;

typedef struct Apresentador {
    char nome[100];
    char categoria_trabalho[100];
    char stream_atual[100];
    StreamTrabalhada *historico;
    int historico_tam;
    int historico_cap;
    struct Apresentador *prox, *ant;
} Apresentador;


//--------------------------------------------------------------------
// 2. PROTÓTIPOS DAS FUNÇÕES
//--------------------------------------------------------------------

// Funções Utilitárias
void limparBuffer();
void lerString(char *destino, int tamanho);
char* tipoCategoriaParaString(TipoCategoria tipo);

// Funções de Busca
Stream* buscarStream(Stream *raiz, const char *nome);
Categoria* buscarCategoria(Categoria *raiz, const char *nome);
Programa* buscarPrograma(Programa *raiz, const char *nome);
Apresentador* buscarApresentador(Apresentador *lista, const char *nome);

// Funções de Inserção
Stream* inserirStream(Stream *raiz, const char *nome, const char *site);
Categoria* inserirCategoria(Categoria *raiz, TipoCategoria tipo, const char *nome);
Programa* inserirPrograma(Programa *raiz, Programa dados);
Apresentador* inserirApresentador(Apresentador *lista, Apresentador dados);

// Funções de Remoção
Programa* removerPrograma(Programa *raiz, const char *nome);
Categoria* removerCategoria(Categoria *raiz, const char *nome);
Programa* minValorPrograma(Programa* no);
Categoria* minValorCategoria(Categoria* no);

// Funções de Exibição/Relatório
void mostrarStreams(Stream *raiz);
void mostrarCategoriasDeStream(Stream *stream);
void mostrarProgramasDeCategoria(Programa *raiz);
void buscarStreamsPorCategoria(Stream *raiz, const char *nome_categoria);
void buscarProgramasPorDiaHorario(Stream *raiz, const char *dia, Horario h);
void buscarStreamsPorTipoCategoria(Stream *raiz, TipoCategoria tipo);
void buscarProgramasPorDiaCategoria(Programa *raiz, const char *dia);
void mostrarApresentadoresDeStream(Apresentador *lista, const char *nome_stream);
void mostrarApresentadoresPorCategoria(Apresentador *lista, const char *nome_categoria);
void mostrarDadosPrograma(Programa *p);

// Funções de Validação e Lógica Auxiliar
int existeProgramaComApresentador(Stream *raiz_streams, const char *nome_apresentador, const char *nome_stream_alvo);
void alterarStreamApresentador(Apresentador *ap, const char *nova_stream, Stream* raiz_streams);


//--------------------------------------------------------------------
// 3. FUNÇÃO MAIN
//--------------------------------------------------------------------

int main() {
    Stream *raizStreams = NULL;
    Apresentador *listaApresentadores = NULL;
    int opcao;

    do {
        printf("\n--- BIBLIOTECA DE STREAMS ---\n");
        printf("1. Cadastrar Stream\n");
        printf("2. Cadastrar Categoria\n");
        printf("3. Cadastrar Programa\n");
        printf("4. Cadastrar Apresentador\n");
        printf("5. Mostrar todas as Streams\n");
        printf("6. Mostrar categorias de uma Stream\n");
        printf("7. Mostrar programas de uma Categoria\n");
        printf("8. Mostrar Streams por Categoria\n");
        printf("9. Mostrar Programas por dia e horario em uma Stream\n");
        printf("10. Mostrar Streams por tipo de Categoria\n");
        printf("11. Mostrar Programas de um dia em uma Categoria\n");
        printf("12. Mostrar Apresentadores de uma Stream\n");
        printf("13. Mostrar Apresentadores por Categoria\n");
        printf("14. Mostrar dados de um Programa\n");
        printf("15. Remover Programa\n");
        printf("16. Remover Categoria\n");
        printf("17. Alterar Stream de um Apresentador\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1: {
                char nome[100], site[100];
                printf("Nome da Stream: ");
                lerString(nome, 100);
                printf("Site da Stream: ");
                lerString(site, 100);
                if (buscarStream(raizStreams, nome)) {
                    printf("ERRO: Stream com este nome ja existe.\n");
                } else {
                    raizStreams = inserirStream(raizStreams, nome, site);
                    printf("Stream '%s' cadastrada com sucesso.\n", nome);
                }
                break;
            }
            case 2: {
                char nome_stream[100], nome_cat[100];
                int tipo_int;
                printf("Nome da Stream para adicionar a categoria: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                if (!s) {
                    printf("ERRO: Stream '%s' nao encontrada.\n", nome_stream);
                } else {
                    printf("Nome da Categoria: ");
                    lerString(nome_cat, 100);
                    if (buscarCategoria(s->arvore_categorias, nome_cat)) {
                        printf("ERRO: Categoria ja existe nesta Stream.\n");
                    } else {
                        printf("Tipo (0-Noticias, 1-Esporte, 2-Entretenimento): ");
                        scanf("%d", &tipo_int);
                        limparBuffer();
                        s->arvore_categorias = inserirCategoria(s->arvore_categorias, (TipoCategoria)tipo_int, nome_cat);
                        printf("Categoria '%s' cadastrada em '%s'.\n", nome_cat, nome_stream);
                    }
                }
                break;
            }
            case 3: {
                char nome_stream[100], nome_cat[100];
                printf("Nome da Stream: ");
                lerString(nome_stream, 100);
                Stream* s = buscarStream(raizStreams, nome_stream);
                if (!s) {
                    printf("ERRO: Stream '%s' nao encontrada.\n", nome_stream);
                    break;
                }

                printf("Nome da Categoria: ");
                lerString(nome_cat, 100);
                Categoria* c = buscarCategoria(s->arvore_categorias, nome_cat);
                if (!c) {
                    printf("ERRO: Categoria '%s' nao encontrada na stream '%s'.\n", nome_cat, nome_stream);
                    break;
                }

                Programa p;
                printf("Nome do Programa: ");
                lerString(p.nome, 100);
                if(buscarPrograma(c->arvore_programas, p.nome)){
                    printf("ERRO: Programa com este nome ja existe nesta categoria.\n");
                    break;
                }

                printf("Nome do Apresentador: ");
                lerString(p.nome_apresentador, 100);
                Apresentador *ap = buscarApresentador(listaApresentadores, p.nome_apresentador);
                if (!ap) {
                    printf("ERRO: Apresentador '%s' nao cadastrado.\n", p.nome_apresentador);
                    break;
                }
                if (strcasecmp(ap->stream_atual, nome_stream) != 0 || strcasecmp(ap->categoria_trabalho, nome_cat) != 0) {
                    printf("ERRO: Apresentador nao trabalha na stream/categoria correta.\n");
                    break;
                }

                printf("Periodicidade (Diario, Semanal, ...): ");
                lerString(p.periodicidade, 50);
                printf("Tempo de duracao (minutos): ");
                scanf("%d", &p.tempo_minutos);
                printf("Horario de inicio (HH MM): ");
                scanf("%d %d", &p.horario_inicio.hora, &p.horario_inicio.minuto);
                limparBuffer();
                printf("Tipo de transmissao (Ao vivo / Sob demanda): ");
                lerString(p.tipo_transmissao, 20);

                c->arvore_programas = inserirPrograma(c->arvore_programas, p);
                printf("Programa '%s' cadastrado com sucesso.\n", p.nome);

                break;
            }
            case 4: {
                Apresentador ap;
                printf("Nome do Apresentador: ");
                lerString(ap.nome, 100);

                if(buscarApresentador(listaApresentadores, ap.nome)){
                    printf("ERRO: Apresentador ja cadastrado.\n");
                    break;
                }

                printf("Stream em que trabalha atualmente: ");
                lerString(ap.stream_atual, 100);
                if (!buscarStream(raizStreams, ap.stream_atual)) {
                    printf("ERRO: Stream de trabalho atual nao cadastrada.\n");
                    break;
                }

                printf("Categoria em que trabalha: ");
                lerString(ap.categoria_trabalho, 100);

                ap.historico = NULL;
                ap.historico_tam = 0;
                ap.historico_cap = 0;

                listaApresentadores = inserirApresentador(listaApresentadores, ap);
                printf("Apresentador '%s' cadastrado.\n", ap.nome);
                break;
            }
            case 5:
                printf("\n--- LISTA DE STREAMS ---\n");
                mostrarStreams(raizStreams);
                break;
            case 6: {
                char nome_stream[100];
                printf("Digite o nome da Stream: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                if(s) {
                    printf("\n--- CATEGORIAS DE '%s' ---\n", s->nome);
                    mostrarCategoriasDeStream(s);
                } else {
                    printf("Stream nao encontrada.\n");
                }
                break;
            }
             case 7: {
                char nome_stream[100], nome_cat[100];
                printf("Nome da Stream: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                if(!s){
                    printf("Stream nao encontrada.\n");
                    break;
                }
                printf("Nome da Categoria: ");
                lerString(nome_cat, 100);
                Categoria *c = buscarCategoria(s->arvore_categorias, nome_cat);
                if(c){
                    printf("\n--- PROGRAMAS DE '%s' EM '%s' ---\n", c->nome, s->nome);
                    mostrarProgramasDeCategoria(c->arvore_programas);
                } else {
                    printf("Categoria nao encontrada nesta stream.\n");
                }
                break;
            }
            case 8: {
                char nome_cat[100];
                printf("Digite o nome da Categoria a buscar: ");
                lerString(nome_cat, 100);
                printf("\n--- STREAMS COM A CATEGORIA '%s' ---\n", nome_cat);
                buscarStreamsPorCategoria(raizStreams, nome_cat);
                break;
            }
            case 9: {
                char nome_stream[100], dia[50];
                Horario h;
                printf("Nome da Stream: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                if (!s) {
                    printf("Stream nao encontrada.\n");
                    break;
                }
                printf("Dia da semana (ex: Semanal, Diario...): ");
                lerString(dia, 50);
                printf("Horario (HH MM): ");
                scanf("%d %d", &h.hora, &h.minuto);
                limparBuffer();
                printf("\n--- PROGRAMAS EM '%s' (%s - %02d:%02d) ---\n", nome_stream, dia, h.hora, h.minuto);
                buscarProgramasPorDiaHorario(s, dia, h);
                break;
            }
            case 10: {
                int tipo_int;
                printf("Tipo da Categoria (0-Noticias, 1-Esporte, 2-Entretenimento): ");
                scanf("%d", &tipo_int);
                limparBuffer();
                TipoCategoria tipo = (TipoCategoria)tipo_int;
                printf("\n--- STREAMS COM CATEGORIAS DO TIPO '%s' ---\n", tipoCategoriaParaString(tipo));
                buscarStreamsPorTipoCategoria(raizStreams, tipo);
                break;
            }
            case 11: {
                char nome_stream[100], nome_cat[100], dia[50];
                printf("Nome da Stream: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                 if (!s) {
                    printf("Stream nao encontrada.\n");
                    break;
                }
                printf("Nome da Categoria: ");
                lerString(nome_cat, 100);
                Categoria *c = buscarCategoria(s->arvore_categorias, nome_cat);
                if(!c){
                    printf("Categoria nao encontrada.\n");
                    break;
                }
                printf("Dia da semana (ex: Semanal, Diario...): ");
                lerString(dia, 50);

                printf("\n--- PROGRAMAS DE '%s' (%s) EM '%s' ---\n", dia, nome_cat, nome_stream);
                buscarProgramasPorDiaCategoria(c->arvore_programas, dia);
                break;
            }
            case 12: {
                 char nome_stream[100];
                 printf("Nome da Stream: ");
                 lerString(nome_stream, 100);
                 printf("\n--- APRESENTADORES DA STREAM '%s' ---\n", nome_stream);
                 mostrarApresentadoresDeStream(listaApresentadores, nome_stream);
                 break;
            }
            case 13: {
                 char nome_cat[100];
                 printf("Nome da Categoria: ");
                 lerString(nome_cat, 100);
                 printf("\n--- APRESENTADORES DA CATEGORIA '%s' ---\n", nome_cat);
                 mostrarApresentadoresPorCategoria(listaApresentadores, nome_cat);
                 break;
            }
            case 14: {
                char nome_stream[100], nome_cat[100], nome_prog[100];
                printf("Nome da Stream: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                if(!s) { printf("Stream nao encontrada.\n"); break; }

                printf("Nome da Categoria: ");
                lerString(nome_cat, 100);
                Categoria *c = buscarCategoria(s->arvore_categorias, nome_cat);
                if(!c) { printf("Categoria nao encontrada.\n"); break; }

                printf("Nome do Programa: ");
                lerString(nome_prog, 100);
                Programa *p = buscarPrograma(c->arvore_programas, nome_prog);
                if(p) {
                    mostrarDadosPrograma(p);
                } else {
                    printf("Programa nao encontrado.\n");
                }
                break;
            }
            case 15: {
                char nome_stream[100], nome_cat[100], nome_prog[100];
                printf("Nome da Stream: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                if(!s) { printf("Stream nao encontrada.\n"); break; }

                printf("Nome da Categoria: ");
                lerString(nome_cat, 100);
                Categoria *c = buscarCategoria(s->arvore_categorias, nome_cat);
                if(!c) { printf("Categoria nao encontrada.\n"); break; }

                printf("Nome do Programa a remover: ");
                lerString(nome_prog, 100);

                c->arvore_programas = removerPrograma(c->arvore_programas, nome_prog);
                printf("Programa '%s' removido (se existia).\n", nome_prog);
                break;
            }
            case 16: {
                char nome_stream[100], nome_cat[100];
                printf("Nome da Stream: ");
                lerString(nome_stream, 100);
                Stream *s = buscarStream(raizStreams, nome_stream);
                if(!s) { printf("Stream nao encontrada.\n"); break; }

                printf("Nome da Categoria a remover: ");
                lerString(nome_cat, 100);
                
                Categoria *c = buscarCategoria(s->arvore_categorias, nome_cat);
                if(c && c->arvore_programas != NULL) {
                    printf("ERRO: Nao e possivel remover categoria com programas cadastrados.\n");
                } else {
                    s->arvore_categorias = removerCategoria(s->arvore_categorias, nome_cat);
                    printf("Categoria '%s' removida (se existia e estava vazia).\n", nome_cat);
                }
                break;
            }
            case 17: {
                char nome_ap[100], nova_stream[100];
                printf("Nome do Apresentador: ");
                lerString(nome_ap, 100);
                Apresentador *ap = buscarApresentador(listaApresentadores, nome_ap);
                if(!ap){
                    printf("Apresentador nao encontrado.\n");
                    break;
                }
                printf("Nova Stream de trabalho: ");
                lerString(nova_stream, 100);
                if(!buscarStream(raizStreams, nova_stream)){
                    printf("ERRO: Nova stream nao esta cadastrada.\n");
                    break;
                }
                alterarStreamApresentador(ap, nova_stream, raizStreams);
                break;
            }
            case 0:
                printf("Saindo do programa...\n");
                // Liberar memória alocada
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}


//--------------------------------------------------------------------
// 4. IMPLEMENTAÇÃO DAS FUNÇÕES
//--------------------------------------------------------------------

// ---- Funções Utilitárias ----
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerString(char *destino, int tamanho) {
    fgets(destino, tamanho, stdin);
    destino[strcspn(destino, "\n")] = 0;
}

char* tipoCategoriaParaString(TipoCategoria tipo) {
    switch (tipo) {
        case NOTICIAS: return "Noticias";
        case ESPORTE: return "Esporte";
        case ENTRETENIMENTO: return "Entretenimento";
        default: return "Desconhecido";
    }
}

// ---- Funções de Busca (Iterativas) ----
Stream* buscarStream(Stream *raiz, const char *nome) {
    Stream *atual = raiz;
    while (atual != NULL) {
        int comparacao = strcasecmp(nome, atual->nome);
        if (comparacao == 0) {
            break;
        } else if (comparacao < 0) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }
    return atual;
}

Categoria* buscarCategoria(Categoria *raiz, const char *nome) {
    Categoria *atual = raiz;
    while (atual != NULL) {
        int comparacao = strcasecmp(nome, atual->nome);
        if (comparacao == 0) {
            break;
        } else if (comparacao < 0) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }
    return atual;
}

Programa* buscarPrograma(Programa *raiz, const char *nome) {
    Programa *atual = raiz;
    while (atual != NULL) {
        int comparacao = strcasecmp(nome, atual->nome);
        if (comparacao == 0) {
            break;
        } else if (comparacao < 0) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }
    return atual;
}

Apresentador* buscarApresentador(Apresentador *lista, const char *nome) {
    Apresentador *atual = lista;
    while (atual != NULL) {
        if (strcasecmp(atual->nome, nome) == 0) {
            return atual;
        }
        atual = atual->prox;
    }
    return NULL;
}

// ---- Funções de Inserção ----
Stream* inserirStream(Stream *raiz, const char *nome, const char *site) {
    if (raiz == NULL) {
        Stream *novo = (Stream*) malloc(sizeof(Stream));
        strcpy(novo->nome, nome);
        strcpy(novo->site, site);
        novo->arvore_categorias = NULL;
        novo->esq = novo->dir = NULL;
        return novo;
    }
    if (strcasecmp(nome, raiz->nome) < 0) {
        raiz->esq = inserirStream(raiz->esq, nome, site);
    } else if (strcasecmp(nome, raiz->nome) > 0) {
        raiz->dir = inserirStream(raiz->dir, nome, site);
    }
    return raiz; 
}

Categoria* inserirCategoria(Categoria *raiz, TipoCategoria tipo, const char *nome) {
     if (raiz == NULL) {
        Categoria *novo = (Categoria*) malloc(sizeof(Categoria));
        strcpy(novo->nome, nome);
        novo->tipo = tipo;
        novo->arvore_programas = NULL;
        novo->esq = novo->dir = NULL;
        return novo;
    }
    if (strcasecmp(nome, raiz->nome) < 0) {
        raiz->esq = inserirCategoria(raiz->esq, tipo, nome);
    } else if (strcasecmp(nome, raiz->nome) > 0) {
        raiz->dir = inserirCategoria(raiz->dir, tipo, nome);
    }
    return raiz;
}

Programa* inserirPrograma(Programa *raiz, Programa dados) {
    if (raiz == NULL) {
        Programa *novo = (Programa*) malloc(sizeof(Programa));
        *novo = dados;
        novo->esq = novo->dir = NULL;
        return novo;
    }
    if (strcasecmp(dados.nome, raiz->nome) < 0) {
        raiz->esq = inserirPrograma(raiz->esq, dados);
    } else if (strcasecmp(dados.nome, raiz->nome) > 0) {
        raiz->dir = inserirPrograma(raiz->dir, dados);
    }
    return raiz;
}

Apresentador* inserirApresentador(Apresentador *lista, Apresentador dados) {
    Apresentador *novo = (Apresentador*) malloc(sizeof(Apresentador));
    *novo = dados;
    novo->prox = novo->ant = NULL;

    if (lista == NULL || strcasecmp(novo->nome, lista->nome) < 0) {
        novo->prox = lista;
        if (lista != NULL) {
            lista->ant = novo;
        }
        return novo;
    }

    Apresentador *atual = lista;
    while (atual->prox != NULL && strcasecmp(novo->nome, atual->prox->nome) > 0) {
        atual = atual->prox;
    }

    novo->prox = atual->prox;
    if (atual->prox != NULL) {
        atual->prox->ant = novo;
    }
    atual->prox = novo;
    novo->ant = atual;
    
    return lista;
}

// ---- Funções de Remoção ----
Programa* minValorPrograma(Programa* no) {
    Programa* atual = no;
    while (atual && atual->esq != NULL)
        atual = atual->esq;
    return atual;
}

Programa* removerPrograma(Programa *raiz, const char *nome) {
    if (raiz == NULL) return NULL;

    int comparacao = strcasecmp(nome, raiz->nome);
    if (comparacao < 0) {
        raiz->esq = removerPrograma(raiz->esq, nome);
    } else if (comparacao > 0) {
        raiz->dir = removerPrograma(raiz->dir, nome);
    } else {
        Programa* temp = NULL;
        if (raiz->esq == NULL) {
            temp = raiz->dir;
            free(raiz);
            return temp;
        } else if (raiz->dir == NULL) {
            temp = raiz->esq;
            free(raiz);
            return temp;
        }
        temp = minValorPrograma(raiz->dir);
        strcpy(raiz->nome, temp->nome);
        strcpy(raiz->periodicidade, temp->periodicidade);
        raiz->tempo_minutos = temp->tempo_minutos;
        raiz->horario_inicio = temp->horario_inicio;
        strcpy(raiz->tipo_transmissao, temp->tipo_transmissao);
        strcpy(raiz->nome_apresentador, temp->nome_apresentador);
        raiz->dir = removerPrograma(raiz->dir, temp->nome);
    }
    return raiz;
}

Categoria* minValorCategoria(Categoria* no) {
    Categoria* atual = no;
    while (atual && atual->esq != NULL)
        atual = atual->esq;
    return atual;
}

Categoria* removerCategoria(Categoria *raiz, const char *nome) {
    if (raiz == NULL) return raiz;

    int comparacao = strcasecmp(nome, raiz->nome);
    if (comparacao < 0) {
        raiz->esq = removerCategoria(raiz->esq, nome);
    } else if (comparacao > 0) {
        raiz->dir = removerCategoria(raiz->dir, nome);
    } else {
        if(raiz->arvore_programas != NULL) {
            printf("AVISO: Categoria nao removida pois contem programas.\n");
            return raiz;
        }
        Categoria* temp = NULL;
        if (raiz->esq == NULL) {
            temp = raiz->dir;
            free(raiz);
            return temp;
        } else if (raiz->dir == NULL) {
            temp = raiz->esq;
            free(raiz);
            return temp;
        }
        temp = minValorCategoria(raiz->dir);
        strcpy(raiz->nome, temp->nome);
        raiz->tipo = temp->tipo;
        raiz->arvore_programas = temp->arvore_programas;
        raiz->dir = removerCategoria(raiz->dir, temp->nome);
    }
    return raiz;
}

// ---- Funções de Exibição / Relatórios ----
void mostrarStreams(Stream *raiz) {
    if (raiz != NULL) {
        mostrarStreams(raiz->esq);
        printf("- Nome: %s | Site: %s\n", raiz->nome, raiz->site);
        mostrarStreams(raiz->dir);
    }
}

// **INÍCIO DA CORREÇÃO**
// Função auxiliar para percorrer a árvore de categorias em ordem (padrão C)
static void percorrerEmostrarCategorias(Categoria *raiz_cat) {
    if (raiz_cat) {
        percorrerEmostrarCategorias(raiz_cat->esq);
        printf("  - Categoria: %s | Tipo: %s\n", raiz_cat->nome, tipoCategoriaParaString(raiz_cat->tipo));
        percorrerEmostrarCategorias(raiz_cat->dir);
    }
}

// Função principal que chama a auxiliar
void mostrarCategoriasDeStream(Stream *s) {
    if (s == NULL) {
        printf("Stream invalida.\n");
        return;
    }
    percorrerEmostrarCategorias(s->arvore_categorias);
}
// **FIM DA CORREÇÃO**

void mostrarProgramasDeCategoria(Programa *raiz) {
     if (raiz != NULL) {
        mostrarProgramasDeCategoria(raiz->esq);
        mostrarDadosPrograma(raiz);
        printf("------------------------\n");
        mostrarProgramasDeCategoria(raiz->dir);
    }
}

void buscarStreamsPorCategoria(Stream *raiz, const char *nome_categoria) {
    if (raiz != NULL) {
        buscarStreamsPorCategoria(raiz->esq, nome_categoria);
        if (buscarCategoria(raiz->arvore_categorias, nome_categoria)) {
            printf("- %s\n", raiz->nome);
        }
        buscarStreamsPorCategoria(raiz->dir, nome_categoria);
    }
}

void auxBuscarProgramasPorDiaHorario(Programa *raiz_prog, const char *dia, Horario h) {
    if(raiz_prog) {
        auxBuscarProgramasPorDiaHorario(raiz_prog->esq, dia, h);
        if (strcasecmp(raiz_prog->periodicidade, dia) == 0 && 
            raiz_prog->horario_inicio.hora == h.hora &&
            raiz_prog->horario_inicio.minuto == h.minuto) {
            mostrarDadosPrograma(raiz_prog);
        }
        auxBuscarProgramasPorDiaHorario(raiz_prog->dir, dia, h);
    }
}

void percorrerCategoriasParaBusca(Categoria* raiz_cat, const char *dia, Horario h) {
    if (raiz_cat) {
        percorrerCategoriasParaBusca(raiz_cat->esq, dia, h);
        auxBuscarProgramasPorDiaHorario(raiz_cat->arvore_programas, dia, h);
        percorrerCategoriasParaBusca(raiz_cat->dir, dia, h);
    }
}

void buscarProgramasPorDiaHorario(Stream *stream, const char *dia, Horario h) {
    if(stream) {
        percorrerCategoriasParaBusca(stream->arvore_categorias, dia, h);
    }
}

void auxBuscarStreamsPorTipo(Categoria *raiz_cat, TipoCategoria tipo, int *encontrou) {
    if (raiz_cat && !(*encontrou)) {
        auxBuscarStreamsPorTipo(raiz_cat->esq, tipo, encontrou);
        if (raiz_cat->tipo == tipo) {
            *encontrou = 1;
            return;
        }
        auxBuscarStreamsPorTipo(raiz_cat->dir, tipo, encontrou);
    }
}

void buscarStreamsPorTipoCategoria(Stream *raiz, TipoCategoria tipo) {
    if (raiz) {
        buscarStreamsPorTipoCategoria(raiz->esq, tipo);
        int encontrou = 0;
        auxBuscarStreamsPorTipo(raiz->arvore_categorias, tipo, &encontrou);
        if (encontrou) {
            printf("- %s\n", raiz->nome);
        }
        buscarStreamsPorTipoCategoria(raiz->dir, tipo);
    }
}

void buscarProgramasPorDiaCategoria(Programa *raiz, const char *dia) {
    if(raiz) {
        buscarProgramasPorDiaCategoria(raiz->esq, dia);
        if(strcasecmp(raiz->periodicidade, dia) == 0) {
            mostrarDadosPrograma(raiz);
        }
        buscarProgramasPorDiaCategoria(raiz->dir, dia);
    }
}

void mostrarApresentadoresDeStream(Apresentador *lista, const char *nome_stream) {
    Apresentador *atual = lista;
    while(atual) {
        if(strcasecmp(atual->stream_atual, nome_stream) == 0) {
            printf("- %s (Categoria: %s)\n", atual->nome, atual->categoria_trabalho);
        }
        atual = atual->prox;
    }
}

void mostrarApresentadoresPorCategoria(Apresentador *lista, const char *nome_categoria) {
     Apresentador *atual = lista;
    while(atual) {
        if(strcasecmp(atual->categoria_trabalho, nome_categoria) == 0) {
            printf("- %s (Stream: %s)\n", atual->nome, atual->stream_atual);
        }
        atual = atual->prox;
    }
}

void mostrarDadosPrograma(Programa *p) {
    if (!p) return;
    printf("  Nome: %s\n", p->nome);
    printf("  Apresentador: %s\n", p->nome_apresentador);
    printf("  Periodicidade: %s\n", p->periodicidade);
    printf("  Duracao: %d min\n", p->tempo_minutos);
    printf("  Horario: %02d:%02d\n", p->horario_inicio.hora, p->horario_inicio.minuto);
    printf("  Transmissao: %s\n", p->tipo_transmissao);
}

// ---- Funções de Validação e Lógica Auxiliar ----
void _verificarProgramasNaCategoria(Programa *raiz_p, const char *nome_ap, int *flag) {
    if(raiz_p && !(*flag)) {
        _verificarProgramasNaCategoria(raiz_p->esq, nome_ap, flag);
        if(strcasecmp(raiz_p->nome_apresentador, nome_ap) == 0) {
            *flag = 1;
        }
        _verificarProgramasNaCategoria(raiz_p->dir, nome_ap, flag);
    }
}

void _verificarCategoriasNaStream(Categoria *raiz_c, const char *nome_ap, int *flag) {
    if(raiz_c && !(*flag)) {
        _verificarCategoriasNaStream(raiz_c->esq, nome_ap, flag);
        _verificarProgramasNaCategoria(raiz_c->arvore_programas, nome_ap, flag);
        _verificarCategoriasNaStream(raiz_c->dir, nome_ap, flag);
    }
}

int existeProgramaComApresentador(Stream *raiz_streams, const char *nome_ap, const char *nome_stream_alvo) {
    Stream *stream_alvo = buscarStream(raiz_streams, nome_stream_alvo);
    if (!stream_alvo) return 0;

    int flag = 0;
    _verificarCategoriasNaStream(stream_alvo->arvore_categorias, nome_ap, &flag);
    return flag;
}

void alterarStreamApresentador(Apresentador *ap, const char *nova_stream, Stream* raiz_streams) {
    if (existeProgramaComApresentador(raiz_streams, ap->nome, ap->stream_atual)) {
        printf("ERRO: O apresentador '%s' ainda possui programas na stream '%s'.\n", ap->nome, ap->stream_atual);
        printf("Remova ou altere o apresentador dos programas antes de mudar sua stream.\n");
        return;
    }
    strcpy(ap->stream_atual, nova_stream);
    printf("A stream do apresentador '%s' foi alterada para '%s' com sucesso.\n", ap->nome, nova_stream);
}