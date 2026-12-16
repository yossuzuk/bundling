#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAXNAME 100
#define MAXSEQ 3000
#define MAXENT 190000
#define MAXBUF 3000

int main(int argc, char *argv[])
{
	FILE *fin;
	FILE *fin1;
	FILE *fin2;
	char bufname[MAXBUF];
	char bufseq[MAXSEQ];
	char buffer[MAXBUF];
	char syscom[MAXNAME];
	char digit[10];
	char atta;
	char yuui;
	int ruijo;
	int aa; /* Variable for buffer[sequence] */
	int entnum;
	int count;
	int aaa, aab, aac;
	int baa;
	int ac;
	int n; /* Variable for comparison. */
	int s; /* Variable for entry number. */
	int bn, bs; /* Variable for buffer structure. */
	int compare;
	int p, q; /* Variable for print.*/

/****** Error message for command ******/
        if(argc!=2) /* Error message for command. */
        {
                printf("classifibvblastx.x : a program for classifying ibv genomic segments\n");
                printf("Use                : classifibvblastx.1 ibv.seq\n");
                exit(1);
        }



        if((fin=fopen(argv[1], "r"))==NULL)
        {
                printf("No fastafile\n"); fflush(stdout);
                exit(1);
        }

	entnum=0;
        while(fgets(buffer, MAXBUF, fin)!=NULL)
        {
                if(buffer[0]=='>')
                {
			++entnum;
		}
	}
	fclose(fin);
/*
printf("%d\n", entnum); fflush(stdout);
*/



	for(baa=1; baa<=entnum; baa++)
	{
		count=0;
	        if((fin=fopen(argv[1], "r"))==NULL)
       		{
       	        	printf("No fastafile\n"); fflush(stdout);
                	exit(1);
        	}
        	while(fgets(buffer, MAXBUF, fin)!=NULL)
        	{
                	if(buffer[0]=='>')
                	{
				++count;
				if(count==baa)
				{
					aab=0;
					for(aaa=1; buffer[aaa]!='\n'; aaa++)
					{
						bufname[aab]=buffer[aaa];
						++aab;
					}
					bufname[aab]='\0';



					fin1=fopen("temp.fas", "w");
					fprintf(fin1, ">"); fflush(stdout);
					for(aaa=0; bufname[aaa]!='\0'; aaa++)
					{
						fprintf(fin1, "%c", bufname[aaa]); fflush(stdout);
					}
					fprintf(fin1, "\n"); fflush(stdout);



					aab=0;	
       		                 	while(fgets(buffer, MAXBUF, fin)!=NULL)
       	                 		{
                                		if(buffer[0]!='>')
                                		{
                                        		for(aaa=0; buffer[aaa]!='\n'; aaa++)
                                        		{
								fprintf(fin1, "%c", buffer[aaa]); fflush(stdout);
								bufseq[aab]=buffer[aaa];
								++aab;
							}
							fprintf(fin1, "\n"); fflush(stdout);
							bufseq[aab]='\0';
						}
						if(buffer[0]=='>')
						{
							goto owari1;
						}
					}
				}
			}
		}
		owari1: ;
		fclose(fin);
		fclose(fin1);



		aaa=0;
/******
		syscom[aaa]='t'; ++aaa; 
******/
		syscom[aaa]='b'; ++aaa; 
		syscom[aaa]='l'; ++aaa; 
		syscom[aaa]='a'; ++aaa; 
		syscom[aaa]='s'; ++aaa; 
		syscom[aaa]='t'; ++aaa; 
/******/
		syscom[aaa]='x'; ++aaa; 
/******/
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='-'; ++aaa; 
		syscom[aaa]='d'; ++aaa; 
		syscom[aaa]='b'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='i'; ++aaa; 
		syscom[aaa]='a'; ++aaa; 
		syscom[aaa]='v'; ++aaa; 
		syscom[aaa]='.'; ++aaa; 
		syscom[aaa]='d'; ++aaa; 
		syscom[aaa]='b'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='-'; ++aaa; 
		syscom[aaa]='q'; ++aaa; 
		syscom[aaa]='u'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]='r'; ++aaa; 
		syscom[aaa]='y'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='t'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]='m'; ++aaa; 
		syscom[aaa]='p'; ++aaa; 
		syscom[aaa]='.'; ++aaa; 
		syscom[aaa]='f'; ++aaa; 
		syscom[aaa]='a'; ++aaa; 
		syscom[aaa]='s'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='-'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]='v'; ++aaa; 
		syscom[aaa]='a'; ++aaa; 
		syscom[aaa]='l'; ++aaa; 
		syscom[aaa]='u'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='1'; ++aaa; 
		syscom[aaa]='0'; ++aaa; 
		syscom[aaa]='0'; ++aaa; 
		syscom[aaa]='.'; ++aaa; 
		syscom[aaa]='0'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='-'; ++aaa; 
		syscom[aaa]='o'; ++aaa; 
		syscom[aaa]='u'; ++aaa; 
		syscom[aaa]='t'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='t'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]='m'; ++aaa; 
		syscom[aaa]='p'; ++aaa; 
		syscom[aaa]='.'; ++aaa; 
		syscom[aaa]='r'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]='s'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='-'; ++aaa; 
		syscom[aaa]='n'; ++aaa; 
		syscom[aaa]='u'; ++aaa; 
		syscom[aaa]='m'; ++aaa; 
		syscom[aaa]='_'; ++aaa; 
		syscom[aaa]='d'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]='s'; ++aaa; 
		syscom[aaa]='c'; ++aaa; 
		syscom[aaa]='r'; ++aaa; 
		syscom[aaa]='i'; ++aaa; 
		syscom[aaa]='p'; ++aaa; 
		syscom[aaa]='t'; ++aaa; 
		syscom[aaa]='i'; ++aaa; 
		syscom[aaa]='o'; ++aaa; 
		syscom[aaa]='n'; ++aaa; 
		syscom[aaa]='s'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='1'; ++aaa; 
		syscom[aaa]='0'; ++aaa; 
		syscom[aaa]='0'; ++aaa; 
		syscom[aaa]='0'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='-'; ++aaa; 
		syscom[aaa]='n'; ++aaa; 
		syscom[aaa]='u'; ++aaa; 
		syscom[aaa]='m'; ++aaa; 
		syscom[aaa]='_'; ++aaa; 
		syscom[aaa]='a'; ++aaa; 
		syscom[aaa]='l'; ++aaa; 
		syscom[aaa]='i'; ++aaa; 
		syscom[aaa]='g'; ++aaa; 
		syscom[aaa]='n'; ++aaa; 
		syscom[aaa]='m'; ++aaa; 
		syscom[aaa]='e'; ++aaa; 
		syscom[aaa]='n'; ++aaa; 
		syscom[aaa]='t'; ++aaa; 
		syscom[aaa]='s'; ++aaa; 
		syscom[aaa]=' '; ++aaa; 
		syscom[aaa]='0'; ++aaa; 
		syscom[aaa]='\0';

		system(syscom);



		printf(">"); fflush(stdout);
		for(aaa=0; bufname[aaa]!='\0'; aaa++)
		{
			printf("%c", bufname[aaa]); fflush(stdout);
		}





	        if((fin2=fopen("temp.res", "r"))==NULL)
       		{
      			printf("No resultfile\n"); fflush(stdout);
                	exit(1);
        	}
        	while(fgets(buffer, MAXBUF, fin2)!=NULL)
        	{
			atta='n';

			if((buffer[0]=='p' && buffer[1]=='b' && buffer[2]=='2')
			|| (buffer[0]=='p' && buffer[1]=='b' && buffer[2]=='1')
			|| (buffer[0]=='p' && buffer[1]=='b' && buffer[2]=='1' && buffer[3]=='-' && buffer[4]=='f' && buffer[5]=='2')
			|| (buffer[0]=='p' && buffer[1]=='a')
			|| (buffer[0]=='p' && buffer[1]=='a' && buffer[2]=='-' && buffer[3]=='x')
			|| (buffer[0]=='h' && buffer[1]=='a')
			|| (buffer[0]=='n' && buffer[1]=='p')
			|| (buffer[0]=='n' && buffer[1]=='a')
			|| (buffer[0]=='m' && buffer[1]=='1')
			|| (buffer[0]=='m' && buffer[1]=='2')
			|| (buffer[0]=='n' && buffer[1]=='s' && buffer[2]=='1')
			|| (buffer[0]=='n' && buffer[1]=='s' && buffer[2]=='2'))
                	{
				atta='y';

				for(aaa=0; !isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; !isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; !isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; !isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; !isspace(buffer[aaa]); aaa++) { ; }
				for(aaa; isspace(buffer[aaa]); aaa++) { ; }

				yuui='n';

				if(buffer[aaa]=='0'
				&& buffer[aaa+1]=='.' 
				&& buffer[aaa+2]=='0' 
				&& buffer[aaa+3]==' ')
				{
					yuui='y';
				}
				else if(buffer[aaa+1]=='e' && buffer[aaa+2]=='-')
				{
					aab=0;
					for(aaa=aaa+3; !isspace(buffer[aaa]); aaa++)
					{
						digit[aab]=buffer[aaa];
						++aab;
					}
					digit[aab]='\0';
					ruijo=atoi(digit);
					if(ruijo>=11)
					{
						yuui='y';
					}
				}

				if(yuui=='y')
				{
					if(buffer[0]=='p' && buffer[1]=='b' && buffer[2]=='2') { printf("pb2"); fflush(stdout); }
					if(buffer[0]=='p' && buffer[1]=='b' && buffer[2]=='1') { printf("pb1"); fflush(stdout); }
					if(buffer[0]=='p' && buffer[1]=='b' && buffer[2]=='1' && buffer[3]=='-' && buffer[4]=='f' && buffer[5]=='2') { printf("pb1"); fflush(stdout); }
					if(buffer[0]=='p' && buffer[1]=='a') { printf("pa"); fflush(stdout); }
					if(buffer[0]=='p' && buffer[1]=='a' && buffer[2]=='-' && buffer[3]=='x') { printf("pa"); fflush(stdout); }
					if(buffer[0]=='h' && buffer[1]=='a') { printf("ha"); fflush(stdout); }
					if(buffer[0]=='n' && buffer[1]=='p') { printf("np"); fflush(stdout); }
					if(buffer[0]=='n' && buffer[1]=='a') { printf("na"); fflush(stdout); }
					if(buffer[0]=='m' && buffer[1]=='1') { printf("m"); fflush(stdout); }
					if(buffer[0]=='m' && buffer[1]=='2') { printf("m"); fflush(stdout); }
					if(buffer[0]=='n' && buffer[1]=='s' && buffer[2]=='1') { printf("ns"); fflush(stdout); }
					if(buffer[0]=='n' && buffer[1]=='s' && buffer[2]=='2') { printf("ns"); fflush(stdout); }

					printf("|"); fflush(stdout);

					goto owari2;

				}

			}



		}

		owari2: ;

		fclose(fin2);

		if(yuui=='n')
		{
			printf("||"); fflush(stdout);
		}

/******
		if(atta=='n')
		{
			printf("ERRORnohomology\n"); fflush(stdout);
			exit(1);
		}
******/

		printf("\n"); fflush(stdout);

                for(aaa=0; bufseq[aaa]!='\0'; aaa++)
                {
                        if(aaa>0 && aaa%60==0)
                        {
                                printf("\n"); fflush(stdout);
                        }
                        printf("%c", bufseq[aaa]);
                }
                printf("\n");



        }
}
