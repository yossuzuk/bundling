#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAXNAME 100 
#define MAXSEQ 10000
#define MAXBUF 1000

int main(int argc, char *argv[])
{
	FILE *fin;
	fpos_t fpos;
	char buffer[MAXBUF];
	char bufname[1000];
	char bufseq[MAXSEQ];
	int aa; /* Variable for buffer[sequence] */
	int aaa, aab;
	int q;
	double totalnuc, ordinanuc, strangenuc;
	double thresh1;

	int ter5len, ter3len;
	int seqlen;
	char ter5seq[100], ter3seq[100];

/****** Error message for command ******/
	if(argc!=4)
	{
		printf("elimseqfasterminal.x : a program to eliminate sequences with specified terminal sequences\n"); fflush(stdout);
		printf("use                  : elimseqfasterminal.x filename 5'terseq 3'terseq\n"); fflush(stdout);
		exit(1);
	}

/******
	ter5len=atoi(argv[3]);
	ter3len=atoi(argv[5]);
******/

	for(aaa=0; argv[2][aaa]!='\0'; aaa++)
	{
		;
	}
	ter5len=aaa;
	for(aaa=0; argv[3][aaa]!='\0'; aaa++)
	{
		; 
	}
	ter3len=aaa;

	if((fin=fopen(argv[1], "r"))==NULL)
	{
		printf("no file\n");
		exit(1);
	}
	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(buffer[0]=='>')
		{
			fgetpos(fin, &fpos);

			aab=0;
			for(aaa=1; buffer[aaa]!='\n'; aaa++)
			{
				bufname[aab]=buffer[aaa];
				++aab;
			}
			bufname[aab]='\0';

			aab=0;
			while(fgets(buffer, MAXBUF, fin)!=NULL)
			{
				if(buffer[0]!='>') /****** sequence ******/
				{
					for(aaa=0; buffer[aaa]!='\n'; aaa++)
					{
						if(isalpha(buffer[aaa]))
						{
							bufseq[aab]=buffer[aaa];
							++aab;
						}
						bufseq[aab]='\0';
					}
				}
				if(buffer[0]=='>')
				{
					goto owari1;
				}
			}
			owari1: ;
			seqlen=aab;

			aab=0;
			for(aaa=0; aaa<ter5len; aaa++)
			{
				ter5seq[aab]=bufseq[aaa];
				++aab;
			}
			ter5seq[aab]='\0';
			aab=0;
			for(aaa=seqlen-ter3len; aaa<seqlen; aaa++)
			{
				ter3seq[aab]=bufseq[aaa];
				++aab;
			}
			ter3seq[aab]='\0';

			if((strcmp(ter5seq, argv[2])==0) && (strcmp(ter3seq, argv[3])==0))
			{
				printf(">"); fflush(stdout);
				for(q=0; bufname[q]!='\0'; q++)
				{
					printf("%c", bufname[q]);
				}
				printf("\n"); fflush(stdout);
				for(q=0; bufseq[q]!='\0'; q++)
				{
					if(q>0 && q%60==0)
					{
						printf("\n"); fflush(stdout);
					}
					printf("%c", bufseq[q]);
				}
				printf("\n");
			}

			fsetpos(fin, &fpos);

			goto owari2;

		}

		owari2: ;

	}

}
