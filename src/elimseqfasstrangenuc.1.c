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
	char bufname[MAXNAME];
	char bufseq[MAXSEQ];
	int aa; /* Variable for buffer[sequence] */
	int aaa, aab;
	int q;
	double totalnuc, ordinanuc, strangenuc;
	double thresh1;

/****** Error message for command ******/
	if(argc!=3)
	{
		printf("elimseqfasstrangenuc.x : a program to eliminate sequences with proportion of strangenuc above threshold\n"); fflush(stdout);
		printf("use                    : elimseqfasstrangenuc.x filename 0.0\n"); fflush(stdout);
		exit(1);
	}

	thresh1=atof(argv[2]);

	if((fin=fopen(argv[1], "r"))==NULL)
	{
		printf("No file.\n");
		exit(1);
	}
	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(buffer[0]=='>')
		{
			fgetpos(fin, &fpos);

			aab=0;
			for(aaa=1; !isspace(buffer[aaa]); aaa++)
			{
				bufname[aab]=buffer[aaa];
				++aab;
			}
			bufname[aab]='\0';

			aab=0;
			totalnuc=0.0;
			ordinanuc=0.0;
			strangenuc=0.0;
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

							totalnuc=totalnuc+1.0;
							if(buffer[aaa]=='T' || buffer[aaa]=='t' 
							|| buffer[aaa]=='U' || buffer[aaa]=='u' 
							|| buffer[aaa]=='C' || buffer[aaa]=='c' 
							|| buffer[aaa]=='A' || buffer[aaa]=='a' 
							|| buffer[aaa]=='G' || buffer[aaa]=='g')
							{
								ordinanuc=ordinanuc+1.0;
							}
							else
							{
								strangenuc=strangenuc+1.0;
							}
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

			if((strangenuc/totalnuc)<=thresh1)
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
