#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXBUF 10000
#define MAXNAME 116000
#define MAXDIG 500

int main(int argc, char *argv[])
{
	FILE *fin;
	char buffer[MAXBUF];
	int aaa, aab, aac, aad;
	int count;

	if(argc!=2)
	{
		printf("elimnotallsegcsv.x : a program to eliminate csv lines with multiple 0,0\n"); fflush(stdout);
		printf("use                : elimnotallsegcsv.x csvfile\n"); fflush(stdout);
		exit(1);
	}

	if((fin=fopen(argv[1], "r"))==NULL)
	{
		printf("no csvfile\n"); fflush(stdout);
		exit(1);
	}

	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(!isspace(buffer[0]))
		{
			count=0;

			for(aaa=0; (buffer[aaa+2]!='\n' && buffer[aaa+2]!='\0'); aaa++)
			{
				if(buffer[aaa]=='0' && buffer[aaa+1]==',' && buffer[aaa+2]=='0')
				{
					++count;
					if(count>=2)
					{
						goto owari1;
					}
				}
			}

			if(count<2)
			{
				printf("%s", buffer); fflush(stdout);
			}

		}
		owari1: ;

/******
printf("%d\n", count); fflush(stdout);
******/

	}
}
