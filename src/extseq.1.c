#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXBUF 100000
#define MAXNAME 1000

int main(int argc, char *argv[])
{
	FILE *fin;
	char buffer[MAXBUF], access[MAXNAME], sequence[MAXBUF];
	int aaa, aab;

	if(argc!=2)
	{
		printf("extseq.1 : a program to extract sequences\n"); fflush(stdout);
		printf("Use      : extseq entryfile\n"); fflush(stdout);
		printf("Example  : extseq ddbj37.hcv.dat\n"); fflush(stdout);
		exit(1);
	}
	if((fin=fopen(argv[1], "r"))==NULL)
	{
		printf("No file\n"); fflush(stdout);
		exit(1);
	}

/*
while(fgets(buffer, MAXBUF, fin)!=NULL)
{
printf("%s", buffer); fflush(stdout);
}
*/

	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(buffer[0]=='V' 
			&& buffer[1]=='E'
			&& buffer[2]=='R'
			&& buffer[3]=='S'
			&& buffer[4]=='I'
			&& buffer[5]=='O'
			&& buffer[6]=='N')
		{
			for(aaa=7; isspace(buffer[aaa]); aaa++) { ; }
			aab=0;
			for(aaa; buffer[aaa]!='.'; aaa++)
			{
				access[aab]=buffer[aaa];
				++aab;
			}
			access[aab]='\0';
			printf(">%s\n", access); fflush(stdout);
			while(fgets(buffer, MAXBUF, fin)!=NULL)
			{
				if(buffer[0]=='O'
					&& buffer[1]=='R'
					&& buffer[2]=='I'
					&& buffer[3]=='G'
					&& buffer[4]=='I'
					&& buffer[5]=='N')
				{
					while(fgets(buffer, MAXBUF, fin)!=NULL)
					{
						if(buffer[0]!='/' && buffer[0]==' ')
						{
							for(aaa=0; isspace(buffer[aaa]); aaa++) { ; }
							for(aaa; !isspace(buffer[aaa]); aaa++) { ; }
							for(aaa; isspace(buffer[aaa]); aaa++) { ; }
							aab=0;
							for(aaa; buffer[aaa]!='\n'; aaa++)
							{
								if(!isspace(buffer[aaa]))
								{
									sequence[aab]=buffer[aaa];
									++aab;
								}
							}
							sequence[aab]='\0';
							printf("%s\n", sequence); fflush(stdout);
						}
						else if(buffer[0]=='/')
						{
/*
							printf("//\n"); fflush(stdout);
*/
							goto owari;
						}
					}
				}
			}
		}
		owari: ;
	}
	fclose(fin);
}
