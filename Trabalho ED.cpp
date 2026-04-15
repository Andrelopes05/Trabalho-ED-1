// Andre Augusto De Souza Lopes R.A 262412390
// Instruções caso realizar uma simulação com 5 processadores colocar o terminal em tela cheia para evitar quebra de moldura
// o tempo medio de cada processador está sendo exibido em tempo real na propria simulação, atualizando a cada tarefa executada
// ao finalizar a simulação tera o resto dos relatorios
// preferi deixar as medias de tempo em float para dar a impressao de Unidade de tempo e segundos
// para acelerar a simulação alterar o Sleep do exibir no TAD
// Usei meuconio pois o pc do trabalho n permitia instalação conio2
#include <stdlib.h>
#include <stdio.h>
#include<ctype.h>
#include<string.h>
#include<windows.h>
#include "meuconio.h"
#include<time.h>
#include "TadPrioridades.h"
#include <conio.h>

struct TpProcessador{
	TpFilaP Fila;
	int qtdProcessos;
	int tempoRestante;   // tempo da tarefa atual
	int ocupado;
	int TempoP;    
};


void Moldura(int CI, int LI, int CF, int LF, int CorT, int CorF)
{
	int i;
	textcolor(CorT);
	textbackground(CorF);
	gotoxy(CI,LI);
	printf("%c",201);
	gotoxy(CF,LI);
	printf("%c",187);
	gotoxy(CI,LF);
	printf("%c",200);
	gotoxy(CF,LF);
	printf("%c",188);
	for(i=CI+1; i<CF; i++)
	{
		gotoxy(i,LI);
		printf("%c",205);
		
		
		gotoxy(i,LF);
		printf("%c",205);
	}
	
	for(i=LI+1; i<LF; i++)
	{
		gotoxy(CI,i);
		printf("%c",186);
		
		
		gotoxy(CF,i);
		printf("%c",186);
	}
	textcolor(7);
	textbackground(0);
}

void ExibeTela()
{
	clrscr();
	textcolor(2);
	Moldura(36,5,90,20,2,7);
	
}

void TelaSimulacao2()
{
	clrscr();
	textcolor(2);
	Moldura(7,2,115,30,2,7);
	Moldura(7,2,115,4,2,7);
	gotoxy(35,6);
	printf("Processador 1");
	gotoxy(82,6);
	printf("Processador 2");
}

void TelaSimulacao3()
{
	clrscr();
	textcolor(2);
	Moldura(7,2,115,30,2,7);
	Moldura(7,2,115,4,2,7);
	gotoxy(11,6);
	printf("Processador 1");
	gotoxy(55,6);
	printf("Processador 2");
	gotoxy(97,6);
	printf("Processador 3");
}

void TelaSimulacao4()
{
	clrscr();
	textcolor(2);
	Moldura(7,2,115,30,2,7);
	Moldura(7,2,115,4,2,7);
	gotoxy(11,6);
	printf("Processador 1");
	gotoxy(39,6);
	printf("Processador 2");
	gotoxy(68,6);
	printf("Processador 3");
	gotoxy(97,6);
	printf("Processador 4");
	
}
void TelaSimulacao5()
{
	clrscr();
	textcolor(2);
	Moldura(7,2,140,30,2,7);
	Moldura(7,2,140,4,2,7);
	gotoxy(11,6);
	printf("Processador 1");
	gotoxy(39,6);
	printf("Processador 2");
	gotoxy(68,6);
	printf("Processador 3");
	gotoxy(97,6);
	printf("Processador 4");
	gotoxy(120,6);
	printf("Processador 5");
	
}
void ExibeTelaFim()
{
	clrscr();
	textcolor(2);
	Moldura(36,5,90,20,2,7);
	
}


int menorFila(TpProcessador P[], int Qtde)
{
    int i;
    int menor = 0;
    int tamMenor, tamAtual;

    for(i = 1; i < Qtde; i++)
    {
        tamMenor = P[menor].Fila.fim + 1;
        tamAtual = P[i].Fila.fim + 1;

        if(tamAtual < tamMenor)
        {
            menor = i;
        }
    }
    return menor;
}
void exibirTempoMedioProcessador(float media, int pos, int Qtde)
{
    int x, y = 7;

    if(Qtde == 2)
    {
        if(pos == 0)
            x = 32;
        else if(pos == 1)
            x = 80;
    }
    else if(Qtde == 3)
    {
        if(pos == 0)
            x = 11;
        else if(pos == 1)
            x = 53;
        else if(pos == 2)
            x = 95;
    }
    else if(Qtde == 4)
    {
        if(pos == 0)
            x = 10;
        else if(pos == 1)
            x = 37;
        else if(pos == 2)
            x = 67;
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

    gotoxy(x, y);
    printf("Tempo Medio: %-6.2f", media);
}



int main()
{
	TpTarefas Tare;
	TpFilaP P;
	TpProcessador Processador[5];
	int Tempo = 0, Qtde, i, pos, intervaloEntrada = 4, ProcessosT = 0,
    qtdGI = 0, qtdGE = 0, qtdLei = 0, qtdImp = 0,
    somaGI = 0, somaGE = 0, somaLei = 0, somaImp = 0,
    tempoTotal;
	float TempoM = 0, mediaGI = 0, mediaGE = 0, mediaLei = 0, mediaImp = 0;
	srand(time(NULL));
	FILE *PtrTxt = fopen("Tarefas.txt","r");
	ExibeTela();
	gotoxy(39,7);
	printf("Escolha de 2 a 5 processadores para simulacao: ");
	scanf("%d",&Qtde);
	while(Qtde < 2 || Qtde > 5)
	{
		gotoxy(39,8);
		printf("Numeros de Processadores Invalidos ");
		Sleep(2000);
		ExibeTela();
		gotoxy(39,7);
		printf("Escolha de 2 a 5 processadores para simulacao ");
	    scanf("%d",&Qtde);
	}	
	if(Qtde == 2)
		TelaSimulacao2();
	if(Qtde == 3)
		TelaSimulacao3();
	else if(Qtde == 4)
		TelaSimulacao4();
	else if(Qtde == 5)
		TelaSimulacao5();			
	for(i = 0;i<Qtde;i++)
	{
		inicializarP(Processador[i].Fila);
		Processador[i].qtdProcessos = 0;
		Processador[i].tempoRestante = 0;
		Processador[i].ocupado = 0;
		Processador[i].TempoP = 0;
	}	
	inicializarP(P);
	fscanf(PtrTxt,"%[^;];%d;%d\n",Tare.Nome,&Tare.TempoTarefa,&Tare.prior);
	while(!feof(PtrTxt))
	{	
		gotoxy(54,3);
		printf("Tempo: %d",Tempo);
		if (Tempo > 0 && Tempo % intervaloEntrada == 0)
		{
		    Tare.TempoChegada = Tempo;
		    pos = menorFila(Processador, Qtde);	
		    if(!filaCheiaP(Processador[pos].Fila.fim))
			{
				inserirP(Processador[pos].Fila, Tare);
				exibirFilaP(Processador[pos].Fila, pos, Qtde);
				fscanf(PtrTxt,"%[^;];%d;%d\n", Tare.Nome, &Tare.TempoTarefa, &Tare.prior);
			}
		}
		for(i = 0; i < Qtde; i++)
		{
			if(Processador[i].ocupado == 0 && !filaVaziaP(Processador[i].Fila.fim))
			{
				Processador[i].ocupado = 1;
				Processador[i].tempoRestante = elementoInicioP(Processador[i].Fila).TempoTarefa;
			}
			if(Processador[i].ocupado == 1)
			{
				Processador[i].tempoRestante--;
		
				if(Processador[i].tempoRestante == 0)
				{
					tempoTotal = Tempo - elementoInicioP(Processador[i].Fila).TempoChegada + 1;
					Processador[i].qtdProcessos++;
					Processador[i].TempoP += Tempo - elementoInicioP(Processador[i].Fila).TempoChegada +1;
					TempoM = (float)Processador[i].TempoP / Processador[i].qtdProcessos;
					if(strcmp(elementoInicioP(Processador[i].Fila).Nome, "Gravacao_Interno") == 0)
					{
						qtdGI++;
						somaGI += tempoTotal;
						mediaGI = (float)somaGI / qtdGI;
					}
					else if(strcmp(elementoInicioP(Processador[i].Fila).Nome, "Gravacao_Externo") == 0)
					{
						qtdGE++;
						somaGE += tempoTotal;
						mediaGE = (float)somaGE / qtdGE;
					}
					else if(strcmp(elementoInicioP(Processador[i].Fila).Nome, "Leitura") == 0)
					{
						qtdLei++;
						somaLei += tempoTotal;
						mediaLei = (float)somaLei / qtdLei;
					}
					else if(strcmp(elementoInicioP(Processador[i].Fila).Nome, "Impressao") == 0)
					{
						qtdImp++;
						somaImp += tempoTotal;
						mediaImp = (float)somaImp / qtdImp;
					}
					exibirTempoMedioProcessador(TempoM, i, Qtde);
					retirarP(Processador[i].Fila);
					Processador[i].ocupado = 0;
					
				}
			}
		}
		if(Tempo % 100 == 0 || (intervaloEntrada == 2 && Tempo % 25 == 0))
		{
			intervaloEntrada = 2 + rand() % 3;
		}
		gotoxy(90,3);
		printf("Tempo de Intervalo: [%d]", intervaloEntrada);
		Tempo++;
	}
	Sleep(2000);
	ExibeTelaFim();
	gotoxy(52,7);
	printf("Simulacao Finalizada");
	gotoxy(48,8);
	printf("Media Gravacao Interna: %.2f", mediaGI);
	gotoxy(48,9);
	printf("Media Gravacao Externa: %.2f", mediaGE);
	gotoxy(48,10);
	printf("Media Leitura: %.2f", mediaLei);
	gotoxy(48,11);
	printf("Media Impressao: %.2f", mediaImp);
	for(i = 0; i < Qtde; i++)
	{
	    gotoxy(48, 12 + i);
	    printf("Quantidade de processos P%d: %d", i + 1, Processador[i].qtdProcessos);
	}
	getch();
	fclose(PtrTxt);
}



