#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXBUF 10000
#define MAXNAME 160000
#define MAXDIG 10

int main(int argc, char *argv[])
{
	FILE *fin, *fin2;
	char buffer[MAXBUF];
	char buffer2[MAXBUF];
	char buffer3[MAXBUF];
	char word[MAXNAME];
	char version[MAXNAME];
	char flag;
	fpos_t pos;
	int aaa, aab, aac, aad;

	if(argc!=3)
	{
		printf("extentver : a program to extract entries with version number from datfile\n"); fflush(stdout);
		printf("Use       : extentver.x datfile    fastafile\n"); fflush(stdout);
		printf("Example   : extentver.x hcv.42.dat fastafile\n"); fflush(stdout);
		exit(1);
	}

	if((fin=fopen(argv[1], "r"))==NULL)
	{
		printf("No datfile\n"); fflush(stdout);
		exit(1);
	}

/******
while(fgets(buffer, MAXBUF, fin)!=NULL)
{
printf("%s", buffer); fflush(stdout);
}
******/

	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
/******/
		fgetpos(fin, &pos);
		strcpy(buffer2, buffer);
/******/
		while(fgets(buffer, MAXBUF, fin)!=NULL)
		{
			if(buffer[0]=='/')
			{
				goto owari;
			}
			else if(buffer[0]=='V'
			     && buffer[1]=='E'
			     && buffer[2]=='R'
			     && buffer[3]=='S'
			     && buffer[4]=='I'
			     && buffer[5]=='O'
			     && buffer[6]=='N')
			{
				for(aaa=7; isspace(buffer[aaa]); aaa++) { ; }
				aab=0;
				for(aaa; (!isspace(buffer[aaa]) && buffer[aaa]!='.' && buffer[aaa]!=','); aaa++)
				{
					word[aab]=buffer[aaa];
					++aab;
				}
				word[aab]='\0';
/******
printf("%s\n", word); fflush(stdout);
******/






				flag='n';
				if((fin2=fopen(argv[2], "r"))==NULL)
				{
					printf("no fastafile\n"); fflush(stdout);
					exit(1);
				}
				while(fgets(buffer3, MAXBUF, fin2)!=NULL)
				{
					if(buffer3[0]=='>')
					{
						aab=0;
						for(aaa=1; (!isspace(buffer3[aaa]) && buffer3[aaa]!='.' && buffer3[aaa]!=',' && buffer3[aaa]!='|'); aaa++)
						{
							version[aab]=buffer3[aaa];
							++aab;
						}
						version[aab]='\0';

						if(strcmp(word, version)==0)
						{
							flag='y';
							goto owari10;
						}
					}
				}
				owari10: ;
				fclose(fin2);






				if(flag=='y')
				{
/******/
					fsetpos(fin, &pos);
					printf("%s", buffer2); fflush(stdout);
/******/
					while(fgets(buffer, MAXBUF, fin)!=NULL)
					{
						if(buffer[0]!='/')
						{
							printf("%s", buffer); fflush(stdout);
						}
						else if(buffer[0]=='/')
						{
							printf("%s", buffer); fflush(stdout);
							goto owari;
						}
					}
				}



				if(flag=='n')
				{
/******/
					fsetpos(fin, &pos);
/******/
					while(fgets(buffer, MAXBUF, fin)!=NULL)
					{
						if(buffer[0]=='/')
						{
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
