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
	char strain[MAXNAME];
	char isolate[MAXNAME];
	char strari;
	char isoari;
	int aaa, aab;
	int countbar;

	if(argc!=2)
	{
		printf("extseq.str.iso1 : a program to extract sequences with strain name and isolate name\n"); fflush(stdout);
		printf("Use             : extseq entryfile\n"); fflush(stdout);
		printf("Example         : extseq ddbj37.hcv.dat\n"); fflush(stdout);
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

		access[0]='\0';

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


			printf(">"); fflush(stdout);
			for(aaa=0; access[aaa]!='\0'; aaa++)
			{
				printf("%c", access[aaa]); fflush(stdout);
			}
			printf("|"); fflush(stdout);



			strain[0]='\0';
			isolate[0]='\0';

			strari='n';
			isoari='n';
			while(fgets(buffer, MAXBUF, fin)!=NULL)
			{

				if(buffer[21]=='/' 
				&& buffer[22]=='s'
				&& buffer[23]=='t'
				&& buffer[24]=='r'
				&& buffer[25]=='a'
				&& buffer[26]=='i'
				&& buffer[27]=='n'
				&& buffer[28]=='=')
				{

					strari='y';







					for(aaa=28; buffer[aaa]!='"'; aaa++) { ; }
					++aaa;
					aab=0;
					for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
					{
						if(!isspace(buffer[aaa]))
						{
							strain[aab]=buffer[aaa];
							++aab;
						}
					}
					strain[aab]='\0';
					if(buffer[aaa]=='"')
					{ ; }
					else if(buffer[aaa]=='\n')
					{
						fgets(buffer, MAXBUF, fin);
						for(aaa=0; isspace(buffer[aaa]); aaa++) { ; }
						for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
						{
							if(!isspace(buffer[aaa]))
							{
								strain[aab]=buffer[aaa];
								++aab;
							}
						}
						strain[aab]='\0';
						if(buffer[aaa]=='"')
						{ ; }
						else if(buffer[aaa]=='\n')
						{
							fgets(buffer, MAXBUF, fin);
							for(aaa=0; isspace(buffer[aaa]); aaa++) { ; }
							for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
							{
								if(!isspace(buffer[aaa]))
								{
									strain[aab]=buffer[aaa];
									++aab;
								}
							}
							strain[aab]='\0';
							if(buffer[aaa]=='"')
							{ ; }
							else if(buffer[aaa]=='\n')
							{
								fgets(buffer, MAXBUF, fin);
								for(aaa=0; isspace(buffer[aaa]); aaa++) { ; }
								for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
								{
									if(!isspace(buffer[aaa]))
									{
										strain[aab]=buffer[aaa];
										++aab;
									}
								}
								strain[aab]='\0';
								if(buffer[aaa]=='"')
								{ ; }
								else if(buffer[aaa]=='\n')
								{
									printf("ERRORstrainname\n"); fflush(stdout);
									exit(1);
								}
							}
						}
					}







				}




				if(buffer[21]=='/' 
				&& buffer[22]=='i'
				&& buffer[23]=='s'
				&& buffer[24]=='o'
				&& buffer[25]=='l'
				&& buffer[26]=='a'
				&& buffer[27]=='t'
				&& buffer[28]=='e'
				&& buffer[29]=='=')
				{


					isoari='y';








					for(aaa=29; buffer[aaa]!='"'; aaa++) { ; }
					++aaa;
					aab=0;
					for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
					{
						if(!isspace(buffer[aaa]))
						{
							isolate[aab]=buffer[aaa];
							++aab;
						}
					}
					isolate[aab]='\0';
					if(buffer[aaa]=='"')
					{ ; }
					else if(buffer[aaa]=='\n')
					{
						fgets(buffer, MAXBUF, fin);
						for(aaa=0; isspace(buffer[aaa]); aaa++) { ; }
						for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
						{
							if(!isspace(buffer[aaa]))
							{
								isolate[aab]=buffer[aaa];
								++aab;
							}
						}
						isolate[aab]='\0';
						if(buffer[aaa]=='"')
						{ ; }
						else if(buffer[aaa]=='\n')
						{
							fgets(buffer, MAXBUF, fin);
							for(aaa=0; isspace(buffer[aaa]); aaa++) { ; }
							for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
							{
								if(!isspace(buffer[aaa]))
								{
									isolate[aab]=buffer[aaa];
									++aab;
								}
							}
							isolate[aab]='\0';
							if(buffer[aaa]=='"')
							{ ; }
							else if(buffer[aaa]=='\n')
							{
								fgets(buffer, MAXBUF, fin);
								for(aaa=0; isspace(buffer[aaa]); aaa++) { ; }
								for(aaa; buffer[aaa]!='"' && buffer[aaa]!='\n'; aaa++)
								{
									if(!isspace(buffer[aaa]))
									{
										isolate[aab]=buffer[aaa];
										++aab;
									}
								}
								isolate[aab]='\0';
								if(buffer[aaa]=='"')
								{ ; }
								else if(buffer[aaa]=='\n')
								{
									printf("ERRORisolatename\n"); fflush(stdout);
									exit(1);
								}
							}
						}
					}






















				}






				if(buffer[0]=='O'
					&& buffer[1]=='R'
					&& buffer[2]=='I'
					&& buffer[3]=='G'
					&& buffer[4]=='I'
					&& buffer[5]=='N')
				{



					if(strari=='y')
					{
						for(aaa=0; strain[aaa]!='\0'; aaa++)
						{
							printf("%c", strain[aaa]); fflush(stdout);
						}
					}
					printf("|"); fflush(stdout);

					if(isoari=='y')
					{
						for(aaa=0; isolate[aaa]!='\0'; aaa++)
						{
							printf("%c", isolate[aaa]); fflush(stdout);
						}
					}
					printf("|"); fflush(stdout);

					printf("\n"); fflush(stdout);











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
