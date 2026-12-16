#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXBUF 10000
#define MAXNAME 10000

int main(int argc, char *argv[])
{
	FILE *fin;
	char buffer[MAXBUF];
	char flag1, flag2;
	char flag3, flag4;
	char name1[MAXNAME];
	char name2[MAXNAME];
	char version[MAXNAME];
	char word[MAXNAME];
	int name1len, name2len;
	int wordlen;
	int aaa, aab, aac, aad;

	if(argc!=4)
	{
		printf("extentsource : a program to extract entries with species name\n"); fflush(stdout);
		printf("use          : extentsource.x name1          name2     datfile\n"); fflush(stdout);
		printf("example      : extentsource.x sedoreoviridae rotavirus hcv.42.dat\n"); fflush(stdout);
		exit(1);
	}

/****** Input names ******/
	aab=0;
	for(aaa=0; isalnum(argv[1][aaa]); aaa++)
	{
		name1[aab]=tolower(argv[1][aaa]);
		++aab;
	}
	name1[aab]='\0';
	name1len=aab;

	aab=0;
	for(aaa=0; isalnum(argv[2][aaa]); aaa++)
	{
		name2[aab]=tolower(argv[2][aaa]);
		++aab;
	}
	name2[aab]='\0';
	name2len=aab;


/******
printf("%s %d\n", name1, name1len); fflush(stdout);
printf("%s %d\n", name2, name2len); fflush(stdout);
******/






	version[0]='\0';
	word[0]='\0';
	if((fin=fopen(argv[3], "r"))==NULL)
	{
		printf("No datfile\n"); fflush(stdout);
		exit(1);
	}
	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(buffer[0]=='/')
		{
			version[0]='\0';
			word[0]='\0';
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
                         for(aaa; (!isspace(buffer[aaa]) && buffer[aaa]!=','); aaa++)
                         {
                                version[aab]=buffer[aaa];
                                ++aab;
                         }
                         version[aab]='\0';
/******
printf("%s\n", version); fflush(stdout);
******/
		}



		else if(buffer[0]=='S'
		     && buffer[1]=='O'
		     && buffer[2]=='U'
		     && buffer[3]=='R'
		     && buffer[4]=='C'
		     && buffer[5]=='E'
		     && buffer[6]==' ')
		{

			aab=0;
			for(aaa=12; buffer[aaa]!='\n'; aaa++)
			{
				if(!isspace(buffer[aaa]))
				{
					word[aab]=tolower(buffer[aaa]);
					++aab;
				}
			}
			word[aab]='\0';

			while(fgets(buffer, MAXBUF, fin)!=NULL)
			{
				if(isspace(buffer[0]))
				{
					for(aaa=12; buffer[aaa]!='\n'; aaa++)
					{
						if(!isspace(buffer[aaa]))
						{
							word[aab]=tolower(buffer[aaa]);
							++aab;
						}
					}
					word[aab]='\0';
				}
				else if(!isspace(buffer[0]))
				{
					goto owari1;
				}
			}

			owari1: ;

			wordlen=aab;



/******
printf("%s\n", word); fflush(stdout);
******/
/******
printf("%d\n", name1len); fflush(stdout);
******/
/******
printf("%d\n", word2len); fflush(stdout);
******/



			flag1='n';
			for(aaa=0; aaa<=(wordlen-name1len); aaa++)
			{
				flag2='y';
				for(aab=0; aab<name1len; aab++)
				{
					if(name1[aab]!=word[aaa+aab])
					{
						flag2='n';
					}
				}
				if(flag2=='y')
				{
					flag1='y';
				}
			}

			flag3='n';
			for(aaa=0; aaa<=(wordlen-name2len); aaa++)
			{
				flag4='y';
				for(aab=0; aab<name2len; aab++)
				{
					if(name2[aab]!=word[aaa+aab])
					{
						flag4='n';
					}
				}
				if(flag4=='y')
				{
					flag3='y';
				}
			}







			if(flag1=='y' || flag3=='y')
			{
				printf("%s\n", version); fflush(stdout);
			}







		}
	}
	fclose(fin);



}
