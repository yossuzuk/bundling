#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXBUF 1000
#define MAXNAME 100

int main(int argc, char *argv[])
{
	FILE *fin;
	char buffer[MAXBUF], access[MAXNAME], leng[MAXNAME];
	int aaa, aab, length, threth, aae;

	if(argc!=3)
	{
		printf("extverlen : a program to display version numbers and sequence lengths if the sequence length was equal or longer than assigned\n"); fflush(stdout);
		printf("Use       : extverlen entryfile length\n"); fflush(stdout);
		printf("Example   : extverlen ddbj37.hcv.dat 0[to display all entries]\n"); fflush(stdout);
		exit(1);
	}
	if((fin=fopen(argv[1], "r"))==NULL)
	{
		printf("No file\n"); fflush(stdout);
		exit(1);
	}
	threth=atoi(argv[2]);

	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(buffer[0]=='L'
			&& buffer[1]=='O'
			&& buffer[2]=='C'
			&& buffer[3]=='U'
			&& buffer[4]=='S')
		{
			for(aaa=5; isspace(buffer[aaa]); aaa++) { ; }
			for(aaa; !isspace(buffer[aaa]); aaa++) { ; }
			for(aaa; isspace(buffer[aaa]); aaa++) { ; }
			aab=0;
			for(aaa; !isspace(buffer[aaa]); aaa++)
			{
				leng[aab]=buffer[aaa];
				++aab;
			}
			leng[aab]='\0';
			length=atoi(leng);
		}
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
			for(aaa; !isspace(buffer[aaa]); aaa++)
			{
				access[aab]=buffer[aaa];
				++aab;
			}
			access[aab]='\0';
			if(threth<=length)
			{
				for(aae=0; access[aae]!='.'; aae++)
				{ printf("%c", access[aae]); fflush(stdout); }
				printf(".", access[aae]); fflush(stdout);
				++aae;
				for(aae; isalnum(access[aae]); aae++)
				{ printf("%c", access[aae]); fflush(stdout); }
				printf("     "); fflush(stdout);
				printf("%d", length); fflush(stdout);
				printf("\n"); fflush(stdout);
			}
		}
	}
	fclose(fin);
}
