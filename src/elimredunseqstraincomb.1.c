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
	FILE *fin1;
	FILE *fin2;
	char buffer1[MAXBUF];
	char buffer2[MAXBUF];
	char word[MAXNAME];
	char fullname[MAXNAME];
	char flag;
	fpos_t pos1, pos2;
	char version[MAXDIG];
	int clmnum, currentclm;
	int aaa, aab, aac, aad;
	int countbar;
	int baa;

	int seg;
	int segnum;
	int commanum;
	char unique[20000]; /* max number of strains */
	int s1, s2;
	char seq1[20000], seq2[20000];
	int s1sitnum, s2sitnum;
	int saa;

	struct sequences{char name[20]; char seq[20000]; char atta;};
	struct sequences sequence1[12];
	struct sequences sequence2[12];

	for(aaa=0; aaa<20000; aaa++)
	{
		unique[aaa]='y';
		seq1[aaa]='\0';
		seq2[aaa]='\0';
	}

	if(argc==1)
	{
		printf("elimredunseqstraincomb.x : a program to eliminate strains with redundant sequences in all sequences\n"); fflush(stdout);
		printf("use                      : elimredunseqstrain.x fastafile csvfile  columknnumbers\n"); fflush(stdout);
		printf("example                  : elimredunseqstrain.1 rota.fas  rota.csv 3 6 9 12 15 18 21 24 27 30 33 [any number]\n"); fflush(stdout);
		exit(1);
	}

/****** Input vernames ******/
	if((fin1=fopen(argv[2], "r"))==NULL)
	{
		printf("no csvfile\n"); fflush(stdout);
		exit(1);
	}

	s1=-1;
	while(fgets(buffer1, MAXBUF, fin1)!=NULL)
	{
		++s1;

		fgetpos(fin1, &pos1);

		if(unique[s1]=='y')
		{
			printf("%s", buffer1); fflush(stdout);

/******
printf("%d\n", argc-1); fflush(stdout);
******/

			seg=3;

				sequence1[seg-3].atta='n';

				commanum=0;

				for(saa=0; (buffer1[saa]!='\n' && buffer1[saa]!='\0'); saa++)
				{
					if(buffer1[saa]==',')
					{
						++commanum;

						if(commanum==(atoi(argv[seg])-1))
						{
							++saa;

							if(isalpha(buffer1[saa]))
							{
								aab=0;
								for(saa; buffer1[saa]!=','; saa++)
								{
									sequence1[seg-3].name[aab]=buffer1[saa];
									++aab;
								}
								sequence1[seg-3].name[aab]='\0';
							}
						}
					}
				}

/******
printf("%s\n", sequence1[seg-3].name); fflush(stdout);
******/


			if((fin2=fopen(argv[1], "r"))==NULL)
			{
				printf("no fastafile\n"); fflush(stdout);
				exit(1);
			}
			while(fgets(buffer2, MAXBUF, fin2)!=NULL)
			{
				if(buffer2[0]=='>')
				{
					aab=0;
					for(aaa=1; (buffer2[aaa]!=',' && buffer2[aaa]!='.' && buffer2[aaa]!='|'); aaa++)
					{
						word[aab]=buffer2[aaa];
						++aab;
					}
					word[aab]='\0';


					seg=3;

						if(strcmp(sequence1[seg-3].name, word)==0)
						{
							sequence1[seg-3].atta='y';


							s1sitnum=0;
							while(fgets(buffer2, MAXBUF, fin2)!=NULL)
							{
								if(buffer2[0]!='>')
								{
									for(aac=0; (buffer2[aac]!='\n' && buffer2[aac]!='\0'); aac++)
									{
										if(isalpha(buffer2[aac]))
										{
											seq1[s1sitnum]=buffer2[aac];
											++s1sitnum;
										}
										seq1[s1sitnum]='\0';
									}
								}
								else if(buffer2[0]=='>')
								{
									goto owari1;
								}
							}
						}
				}
			}
			owari1: ;
			fclose(fin2);

/******
for(seg=3; seg<=(argc-1); seg++)
{
printf("%s\n", sequence1[seg-3].seq); fflush(stdout);
}
******/


			seg=3;

			if(sequence1[seg-3].atta=='n')
			{
				printf("sequence not found\n"); fflush(stdout);
				exit(1);
			}




/******
printf("%s\n", seq1); fflush(stdout);
******/



			s2=s1;
			while(fgets(buffer1, MAXBUF, fin1)!=NULL)
			{
				++s2;

				if(unique[s2]=='y')
				{

					seg=3;

						sequence2[seg-3].atta='n';

						commanum=0;

						for(saa=0; (buffer1[saa]!='\n' && buffer1[saa]!='\0'); saa++)
						{
							if(buffer1[saa]==',')
							{
								++commanum;

								if(commanum==(atoi(argv[seg])-1))
								{
									++saa;

									if(isalpha(buffer1[saa]))
									{
										aab=0;
										for(saa; buffer1[saa]!=','; saa++)
										{
											sequence2[seg-3].name[aab]=buffer1[saa];
											++aab;
										}
										sequence2[seg-3].name[aab]='\0';
									}
								}
							}
						}

					if((fin2=fopen(argv[1], "r"))==NULL)
					{
						printf("no fastafile\n"); fflush(stdout);
						exit(1);
					}
					while(fgets(buffer2, MAXBUF, fin2)!=NULL)
					{
						if(buffer2[0]=='>')
						{
							aab=0;
							for(aaa=1; (buffer2[aaa]!=',' && buffer2[aaa]!='.' && buffer2[aaa]!='|'); aaa++)
							{
								word[aab]=buffer2[aaa];
								++aab;
							}
							word[aab]='\0';

							seg=3;

								if(strcmp(sequence2[seg-3].name, word)==0)
								{
									sequence2[seg-3].atta='y';

									s2sitnum=0;
									while(fgets(buffer2, MAXBUF, fin2)!=NULL)
									{
										if(buffer2[0]!='>')
										{
											for(aac=0; (buffer2[aac]!='\n' && buffer2[aac]!='\0'); aac++)
											{
												if(isalpha(buffer2[aac]))
												{
													seq2[s2sitnum]=buffer2[aac];
													++s2sitnum;
												}
												seq2[s2sitnum]='\0';
											}
										}
										else if(buffer2[0]=='>')
										{
											goto owari2;
										}
									}
								}
						}
					}
					owari2: ;
					fclose(fin2);

					seg=3;

					if(sequence2[seg-3].atta=='n')
					{
						printf("sequence not foune\n"); fflush(stdout);
						exit(1);
					}

/******
printf("%s\n", seq1); fflush(stdout);
printf("%s\n", seq2); fflush(stdout);
******/

					if(strcmp(seq1, seq2)==0)
					{
						unique[s2]='n';
					}



				}
			}
		}
       		fsetpos(fin1, &pos1);



	}
	fclose(fin1);

}
