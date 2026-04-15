#define MAXFILA 1000


struct TpTarefas
{
	char Nome[50];
	int TempoTarefa;
	int prior;
	int TempoChegada;
};

struct TpFilaP
{
	int fim;
	TpTarefas fila[MAXFILA];
};

void inicializarP(TpFilaP &fp);
char filaVaziaP(int fim);
char filaCheiaP(int fim);
void inserirP(TpFilaP &fp, TpTarefas Tarefas);
TpTarefas retirarP(TpFilaP &fp);
TpTarefas elementoInicioP(TpFilaP fp);
TpTarefas elementoFimP(TpFilaP fp);
void exibirFilaP(TpFilaP fp,int pos);


void inicializarP(TpFilaP &fp)
{
	fp.fim = -1;
}


char filaVaziaP(int fim)
{
	return fim == -1;
}


char filaCheiaP(int fim)
{
	return fim == MAXFILA - 1;
}


void inserirP(TpFilaP &fp, TpTarefas Tarefa)
{
	fp.fila[++fp.fim] = Tarefa;
	TpTarefas  aux;
	int cont=fp.fim;
	
	while(cont>0 && fp.fila[cont].prior > fp.fila[cont-1].prior) 
	{
		aux = fp.fila[cont];
		fp.fila[cont] = fp.fila[cont-1];
		fp.fila[cont-1] = aux;
		cont--;
	}
	
}


TpTarefas retirarP(TpFilaP &fp)
{
	TpTarefas tarefas;
	int i;
	
	tarefas = fp.fila[0];
	for(i=0; i<fp.fim; i++)
		fp.fila[i] = fp.fila[i+1];
	fp.fim--;
	
	return tarefas;
}

 
TpTarefas elementoInicioP(TpFilaP fp)
{
	return fp.fila[0];
}

//Função que exibe o elemento fim da fila
TpTarefas elementoFimP(TpFilaP fp)
{
	return fp.fila[fp.fim];
}


//Função que exibe todo o conteudo de dentro da fila
void exibirFilaP(TpFilaP fp, int pos, int Qtde)
{
    TpTarefas aux;
    int y = 9;
    int x;
    if(Qtde == 2)
    {
    	if(pos == 0)
	        x = 33;
	    else if(pos == 1)
	        x = 80;
    }
	else if(Qtde == 3)
	{
		if(pos == 0)
	        x = 13;
	    else if(pos == 1)
	        x = 55;
	    else if(pos == 2)
	        x = 95;
	    else
	        x = 13;
	}
	else if(Qtde == 4)
	{
		if(pos == 0)
	        x = 11;
	    else if(pos == 1)
	        x = 38;
	    else if(pos == 2)
	        x = 68;
	    else if(pos == 3)
	        x = 95;
	}
	else if(Qtde == 5)
    {
    	if(pos == 0)
            x = 10;
        else if(pos == 1)
            x = 37;
        else if(pos == 2)
            x = 67;
        else if(pos == 3)
            x = 95;
        else if(pos == 4)
         	x = 125;
    }
    while(!filaVaziaP(fp.fim))
    {
        aux = retirarP(fp);
        gotoxy(x, y);
        printf("%-20s", aux.Nome);
        Sleep(50);
        y++;
    }
}
