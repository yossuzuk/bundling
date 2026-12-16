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
	char name1[200];
	char seq1[20000], seq2[20000];
	int s1namenum;
	int s1sitnum, s2sitnum;
	int saa;
	int output;

	struct sequences{char name[20]; char seq[5000]; char atta;};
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
		printf("combsegseqcsv.x : a program to combine segment sequences in csv file\n"); fflush(stdout);
		printf("use             : elimredunseqstrain.x fastafile csvfile  columknnumbers\n"); fflush(stdout);
		printf("example         : elimredunseqstrain.1 rota.fas  rota.csv 3 6 9 12 15 18 21 24 27 30 33 [any number]\n"); fflush(stdout);
		exit(1);
	}

/****** Input vernames ******/
	if((fin1=fopen(argv[2], "r"))==NULL)
	{
		printf("no csvfile\n"); fflush(stdout);
		exit(1);
	}

	while(fgets(buffer1, MAXBUF, fin1)!=NULL)
	{

			for(seg=3; seg<=(argc-1); seg++)
			{
				sequence1[seg-3].atta='n';
			}

			for(seg=3; seg<=(argc-1); seg++)
			{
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
					fgetpos(fin2, &pos2);
					
					aab=0;
					for(aaa=1; (buffer2[aaa]!=',' && buffer2[aaa]!='.' && buffer2[aaa]!='|'); aaa++)
					{
						word[aab]=buffer2[aaa];
						++aab;
					}
					word[aab]='\0';

					for(seg=3; seg<=(argc-1); seg++)
					{
						if(strcmp(sequence1[seg-3].name, word)==0)
						{
							sequence1[seg-3].atta='y';

/******
printf("OK1\n"); fflush(stdout);
******/

							s1sitnum=0;
							while(fgets(buffer2, MAXBUF, fin2)!=NULL)
							{
								if(buffer2[0]!='>')
								{
/******
printf("OK2\n"); fflush(stdout);
******/
									for(aac=0; (buffer2[aac]!='\n' && buffer2[aac]!='\0'); aac++)
									{
										if(isalpha(buffer2[aac]))
										{
											sequence1[seg-3].seq[s1sitnum]=buffer2[aac];
											++s1sitnum;
										}
										sequence1[seg-3].seq[s1sitnum]='\0';
									}
								}
								else if(buffer2[0]=='>')
								{
									fsetpos(fin2, &pos2);
									goto owari1;
								}
							}
						}
					}
				}
				owari1: ;
/******
printf("OK3\n"); fflush(stdout);
******/
			}
			fclose(fin2);

/******
for(seg=3; seg<=(argc-1); seg++)
{
printf("%s\n", sequence1[seg-3].seq); fflush(stdout);
}
******/


			for(seg=3; seg<=(argc-1); seg++)
			{
				if(sequence1[seg-3].atta=='n')
				{
					printf("sequence not found\n"); fflush(stdout);
					exit(1);
				}
			}





			s1namenum=0;
			for(seg=3; seg<=(argc-1); seg++)
			{
				for(aaa=0; sequence1[seg-3].name[aaa]!='\0'; aaa++)
				{
					name1[s1namenum]=sequence1[seg-3].name[aaa];
					++s1namenum;
				}
				name1[s1namenum]='|';
				++s1namenum;
				name1[s1namenum]='\0';
			}

			s1sitnum=0;
			for(seg=3; seg<=(argc-1); seg++)
			{
				for(aaa=0; sequence1[seg-3].seq[aaa]!='\0'; aaa++)
				{
					seq1[s1sitnum]=sequence1[seg-3].seq[aaa];
					++s1sitnum;
				}
				seq1[s1sitnum]='\0';
			}



			printf(">"); fflush(stdout);
			for(aaa=0; name1[aaa]!='\0'; aaa++)
			{
				printf("%c", name1[aaa]); fflush(stdout);
			}
			printf("\n"); fflush(stdout);







                        output=0;
                        for(aaa=0; seq1[aaa]!='\0'; aaa++)
                        {
                                if(isalpha(seq1[aaa]))
                                {
                                        printf("%c", seq1[aaa]); fflush(stdout);
                                }
/******
                                if(isalpha(seq1[aaa]))
                                {
                                        if(output>0 && output%60==0)
                                        {
                                                printf("\n"); fflush(stdout);
                                        }
                                        ++output;
                                        printf("%c", seq1[aaa]); fflush(stdout);
                                }
******/
                        }
                        printf("\n"); fflush(stdout);










	}
	fclose(fin1);

}
