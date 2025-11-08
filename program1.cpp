struct tree{
    struct tree *esq;
    struct tree *dir;
    int simbolo;
    int frequencia;
}typedef struct tree Tree;

void exibeTree(Tree *raiz, int x, int y, int dist){
    if(raiz != NULL){
        if(dist < 2) dist = 2;
        gotoxy(x,y);
        printf("%d", raiz->simbolo);
        if(raiz->esq != NULL){
            gotoxy(x - dist/2, y + 1);
            printf("/");
        }
        if(raiz->dir != NULL){
            gotoxy(x + dist/2, y + 1);
            printf("\\");
        }
        exibeTree(raiz->esq, x - dist, y + 2, dist / 2);
        exibeTree(raiz->dir, x + dist, y + 2, dist / 2);
    }
}

void exibeLista(char *nomeArquivo){
    FILE *arq = fopen(nomeArquivo, "rb");
    if(arq == NULL){
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
    }
    else{
    listaregistros Reg;
    do{
        fread(&Reg, sizeof(listaregistros), 1, arq);
        printf("Simbolo: %d\nPalavra:%sFrequencia: %d\nCódigo Huffman: %s", Reg.simbolo, Reg.frequencia, Reg.palavra, Reg.codigo);
    }while(Reg != NULL);
    }
    fclose(arq);
}

int altura(Tree *raiz) {
    if (raiz == NULL)
        return 0;
    int esq = altura(raiz->esq);
    int dir = altura(raiz->dir);
    if (esq > dir)
        return esq + 1;
    else
        return dir + 1;
}

void exibir(Tree *raiz, char *nomeArquivo){
    system("cls");
    printf("Exibir Árvore de Huffman\n");
    exibeTree(raiz, 40, 2, altura(raiz) * 4);
    printf("\n\n\n\n\n");
    exibeLista(nomeArquivo);
}

*Tree criaNo(int simbolo, int frequencia){
    Tree *novo = (Tree*)malloc(sizeof(Tree));
    novo->simbolo = simbolo;
    novo->frequencia = frequencia;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

void ordenarLista(Lista **lista){
    int trocou;
    Lista i, j, aux;
    do{
        trocou = 0;
        for(i = *lista; i != NULL && i->prox != NULL; i = i->prox){
            if(i->frequencia > i->prox->frequencia){
                aux = i->prox;
                i->prox = aux->prox;
                aux->prox = i;
                trocou = 1;
            }
        }
    }while(trocou);
}

void criaArvore(listaregistros *lista){
    listaregistros *no = lista;
    Lista *listaTree = NULL, *temp = NULL;
    while(no != NULL){
        if(listaTree == NULL){
            listaTree = (Lista*)malloc(sizeof(Lista));
            listaTree->no = criaNo(no->simbolo, no->frequencia);
            temp = listaTree;
            temp = temp->prox = (Lista*)malloc(sizeof(Lista));
        }else{
            temp->no = criaNo(no->simbolo, no->frequencia);
            temp->prox = (Lista*)malloc(sizeof(Lista));
            temp = temp->prox;
            no = no->prox;
        }
    }

    temp = listaTree;

    while(temp != NULL){
        if(temp->prox == NULL)  flag = 1;

        if(flag){
            listaTree = (Lista*)malloc(sizeof(Lista));
            listaTree->no = novoNo;
            listaTree->prox = NULL;
            temp = listaTree;
            flag = 0;
        }

        Tree *novoNo = (Tree*)malloc(sizeof(Tree));
        Tree *esq = temp->no;
        Tree *dir = temp->prox->no;

        novoNo->esq = esq;
        novoNo->dir = dir;
        novoNo->frequencia = esq->frequencia + dir->frequencia;
        
        temp = temp->prox->prox;

    }
}