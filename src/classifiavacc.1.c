#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAXNAME 200
#define MAXENT 1500000
#define MAXBUF 1000

int main(int argc, char *argv[])
{
	char kaita[MAXENT];
	char atta;
	char buffer[MAXBUF];

	char name[MAXNAME];

	char acc[12][MAXNAME];
	char type[12][MAXNAME];
	int len[12];

	char bufname[MAXNAME];
	char bufacc[MAXNAME];
	char buftype[MAXNAME];
	int bufseg;
	int buflen;

	FILE *fin;

        fpos_t pos;
        fpos_t pos1;

	int totalseg;
/******/
	int seg[12];
/******/
	int aaa, aab;
	int baa;
	int seqcount;
	int seqnum;
	int n; /* Variable for comparison. */
	int s; /* Variable for entry number. */
	int compare;

/******
	seg[0]:none
	seg[1]:VP1
	seg[2]:VP2
	seg[3]:VP3
	seg[4]:VP4
	seg[5]:VP6
	seg[6]:VP7
	seg[7]:NSP1
	seg[8]:NSP2
	seg[9]:NSP3
	seg[10]:NSP4
	seg[11]:NSP5
******/

	if(argc!=2)
	{
		printf("classifibvacc.x : a program to extract accession number of each segment with longest sequence\n");
		printf("use             : classifibvacc.1 ibv.seq\n");
		exit(1);
	}

	if((fin=fopen(argv[1], "r"))==NULL)
	{
		printf("No file.\n");
		exit(1);
	}
	seqnum=0;
	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(buffer[0]=='>')
		{
			++seqnum;
		}
	}
	fclose(fin);

/******
printf("%d\n", seqnum); fflush(stdout); exit(1);
******/

	totalseg=0;

	for(aaa=1; aaa<=seqnum; aaa++)
	{
		kaita[aaa]='n';
	}






	for(baa=1; baa<=seqnum; baa++)
	{
		if(kaita[baa]=='n')
		{
			for(aaa=0; aaa<=11; aaa++)
			{
				acc[aaa][0]='\0';
				type[aaa][0]='\0';
				len[aaa]=0;
/******/
				seg[aaa]=0;
/******/
			}

			if((fin=fopen(argv[1], "r"))==NULL)
			{
				printf("No file\n");
				exit(1);
			}

			seqcount=0;
			while(fgets(buffer, MAXBUF, fin)!=NULL)
			{
				if(buffer[0]=='>')
				{
					++seqcount;

					if(seqcount==baa)
					{
/******/
						bufname[0]='\0';
						bufacc[0]='\0';
						buftype[0]='\0';;
						bufseg=0;
						buflen=0;
/******/
                				fgetpos(fin, &pos);

						kaita[seqcount]='y';
/******/
						aab=0;
						for(aaa=1; buffer[aaa]!='|'; aaa++)
						{
							bufacc[aab]=buffer[aaa];
							++aab;
						}
						bufacc[aab]='\0';
/******/
						++aaa;

						name[0]='|';

						aab=1;
						for(aaa; buffer[aaa]!='|'; aaa++)
						{
							if(!isspace(buffer[aaa]))
							{
								name[aab]=buffer[aaa];
								++aab;
							}
						}
						name[aab]='|';
						++aab;
						++aaa;
						for(aaa; buffer[aaa]!='|'; aaa++)
						{
							if(!isspace(buffer[aaa]))
							{
								name[aab]=buffer[aaa];
								++aab;
							}
						}
						name[aab]='|';
						++aab;

						name[aab]='\0';

						if(buffer[aaa+1]=='|')
						{
							bufseg=0;
/******/
							++seg[0];
/******/
						}
						if(isalpha(buffer[aaa+1]))
						{

                                                        if(buffer[aaa+1]=='p' && buffer[aaa+2]=='b' && buffer[aaa+3]=='2') { bufseg=1; ++seg[1]; }
                                                        if(buffer[aaa+1]=='p' && buffer[aaa+2]=='b' && buffer[aaa+3]=='1') { bufseg=2; ++seg[2]; }
                                                        if(buffer[aaa+1]=='p' && buffer[aaa+2]=='a') { bufseg=3; ++seg[3]; }
                                                        if(buffer[aaa+1]=='h' && buffer[aaa+2]=='a') { bufseg=4; ++seg[4]; }
                                                        if(buffer[aaa+1]=='n' && buffer[aaa+2]=='p') { bufseg=5; ++seg[5]; }
                                                        if(buffer[aaa+1]=='n' && buffer[aaa+2]=='a') { bufseg=6; ++seg[6]; }
                                                        if(buffer[aaa+1]=='m') { bufseg=7; ++seg[7]; }
                                                        if(buffer[aaa+1]=='n' && buffer[aaa+2]=='s') { bufseg=8; ++seg[8]; }



/******
							if(buffer[aaa+1]=='V')
							{
								if(buffer[aaa+3]=='1') { bufseg=1; ++seg[1]; }
								if(buffer[aaa+3]=='2') { bufseg=2; ++seg[2]; }
								if(buffer[aaa+3]=='3') { bufseg=3; ++seg[3]; }
								if(buffer[aaa+3]=='4') { bufseg=4; ++seg[4]; }
								if(buffer[aaa+3]=='6') { bufseg=5; ++seg[5]; }
								if(buffer[aaa+3]=='7') { bufseg=6; ++seg[6]; }
							}
							if(buffer[aaa+1]=='N')
							{
								if(buffer[aaa+4]=='1') { bufseg=7; ++seg[7]; }
								if(buffer[aaa+4]=='2') { bufseg=8; ++seg[8]; }
								if(buffer[aaa+4]=='3') { bufseg=9; ++seg[9]; }
								if(buffer[aaa+4]=='4') { bufseg=10; ++seg[10]; }
								if(buffer[aaa+4]=='5') { bufseg=11; ++seg[11]; }
							}
******/
/******
							++aaa;

							for(aaa; buffer[aaa]!='|'; aaa++) { ; }

							++aaa;

							aab=0;
							for(aaa; buffer[aaa]!='|'; aaa++)
							{
								buftype[aab]=buffer[aaa];
								++aab;
							}
							buftype[aab]='\0';
******/






						}

						buflen=0;
						while(fgets(buffer, MAXBUF, fin)!=NULL)
						{
							if(buffer[0]!='>')
							{
								for(aaa=0; buffer[aaa]!='\n'; aaa++)
								{
/******
									if(isalpha(buffer[aaa]))
******/
									if(buffer[aaa]=='T' || buffer[aaa]=='t'
									|| buffer[aaa]=='U' || buffer[aaa]=='u'
									|| buffer[aaa]=='C' || buffer[aaa]=='c'
									|| buffer[aaa]=='A' || buffer[aaa]=='a'
									|| buffer[aaa]=='G' || buffer[aaa]=='g')
									{
										++buflen;
									}
								}
							}
							if(buffer[0]=='>')
							{
								goto owari2;
							}
						}
						owari2: ;







						if(len[bufseg]<buflen)
						{
							aab=0;
							for(aaa=0; bufacc[aaa]!='\0'; aaa++)
							{
								acc[bufseg][aab]=bufacc[aaa];
								++aab;
							}
							acc[bufseg][aab]='\0';






/******
							aab=0;
							for(aaa=0; buftype[aaa]!='\0'; aaa++)
							{
								type[bufseg][aab]=buftype[aaa];
								++aab;
							}
							type[bufseg][aab]='\0';
******/






							len[bufseg]=buflen;
						}
/******/
                                                fsetpos(fin, &pos);
/******/
						while(fgets(buffer, MAXBUF, fin)!=NULL) /****** searching for the same name ******/
						{

							if(buffer[0]=='>')
							{
								++seqcount;

								if(kaita[seqcount]=='n')
								{



/******/
									bufname[0]='\0';
									bufacc[0]='\0';
									buftype[0]='\0';;
									bufseg=0;
									buflen=0;
/******/



			                				fgetpos(fin, &pos1);

									aab=0;
									for(aaa=1; buffer[aaa]!='|'; aaa++)
									{
										bufacc[aab]=buffer[aaa];
										++aab;
									}
									bufacc[aab]='\0';

									++aaa;

									bufname[0]='|';

									aab=1;
									for(aaa; buffer[aaa]!='|'; aaa++)
									{
										if(!isspace(buffer[aaa]))
										{
											bufname[aab]=buffer[aaa];
											++aab;
										}
									}
									bufname[aab]='|';
									++aab;
									++aaa;
									for(aaa; buffer[aaa]!='|'; aaa++)
									{
										if(!isspace(buffer[aaa]))
										{
											bufname[aab]=buffer[aaa];
											++aab;
										}
									}
									bufname[aab]='|';
									++aab;
									bufname[aab]='\0';

									if(buffer[aaa+1]=='|')
									{
										bufseg=0;
									}
									if(isalpha(buffer[aaa+1]))
									{
                                                                                if(buffer[aaa+1]=='p' && buffer[aaa+2]=='b' && buffer[aaa+3]=='2') { bufseg=1; }
                                                                                if(buffer[aaa+1]=='p' && buffer[aaa+2]=='b' && buffer[aaa+3]=='1') { bufseg=2; }
                                                                                if(buffer[aaa+1]=='p' && buffer[aaa+2]=='a') { bufseg=3; }
                                                                                if(buffer[aaa+1]=='h' && buffer[aaa+2]=='a') { bufseg=4; }
                                                                                if(buffer[aaa+1]=='n' && buffer[aaa+2]=='p') { bufseg=5; }
                                                                                if(buffer[aaa+1]=='n' && buffer[aaa+2]=='a') { bufseg=6; }
                                                                                if(buffer[aaa+1]=='m') { bufseg=7; }
                                                                                if(buffer[aaa+1]=='n' && buffer[aaa+2]=='s') { bufseg=8; }






/******
										if(buffer[aaa+1]=='V')
										{

											if(buffer[aaa+3]=='1') { bufseg=1; }
											if(buffer[aaa+3]=='2') { bufseg=2; }
											if(buffer[aaa+3]=='3') { bufseg=3; }
											if(buffer[aaa+3]=='4') { bufseg=4; }
											if(buffer[aaa+3]=='6') { bufseg=5; }
											if(buffer[aaa+3]=='7') { bufseg=6; }
										}
										if(buffer[aaa+1]=='N')
										{
											if(buffer[aaa+4]=='1') { bufseg=7; }
											if(buffer[aaa+4]=='2') { bufseg=8; }
											if(buffer[aaa+4]=='3') { bufseg=9; }
											if(buffer[aaa+4]=='4') { bufseg=10; }
											if(buffer[aaa+4]=='5') { bufseg=11; }
										}

******/




									}






/******
									for(aaa=aaa+1; buffer[aaa]!='|'; aaa++) { ; }
									aab=0;
									for(aaa=aaa+1; buffer[aaa]!='|'; aaa++)
									{
										buftype[aab]=buffer[aaa];
										++aab;
									}
									buftype[aab]='\0';
******/





									if(strcmp(name, bufname)==0)
									{
										kaita[seqcount]='y';
/******/
/******/
                                                                                if(bufseg==0) { ++seg[0]; }
                                                                                if(bufseg==1) { ++seg[1]; }
                                                                                if(bufseg==2) { ++seg[2]; }
                                                                                if(bufseg==3) { ++seg[3]; }
                                                                                if(bufseg==4) { ++seg[4]; }
                                                                                if(bufseg==5) { ++seg[5]; }
                                                                                if(bufseg==6) { ++seg[6]; }
                                                                                if(bufseg==7) { ++seg[7]; }
                                                                                if(bufseg==8) { ++seg[8]; }
                                                                                if(bufseg==9) { ++seg[9]; }
                                                                                if(bufseg==10) { ++seg[10]; }
                                                                                if(bufseg==11) { ++seg[11]; }
/******/




										buflen=0;
										while(fgets(buffer, MAXBUF, fin)!=NULL)
										{
											if(buffer[0]!='>')
											{
												for(aaa=0; buffer[aaa]!='\n'; aaa++)
												{
/******
													if(isalpha(buffer[aaa]))
******/
													if(buffer[aaa]=='T' || buffer[aaa]=='t'
													|| buffer[aaa]=='U' || buffer[aaa]=='u'
													|| buffer[aaa]=='C' || buffer[aaa]=='c'
													|| buffer[aaa]=='A' || buffer[aaa]=='a'
													|| buffer[aaa]=='G' || buffer[aaa]=='g')
													{
														++buflen;
													}
												}
											}
											if(buffer[0]=='>')
											{
												goto owari3;
											}
										}
										owari3: ;
/******/
/******/
										if(len[bufseg]<buflen)
										{
											aab=0;
											for(aaa=0; bufacc[aaa]!='\0'; aaa++)
											{
												acc[bufseg][aab]=bufacc[aaa];
												++aab;
											}
											acc[bufseg][aab]='\0';






/******
											aab=0;
											for(aaa=0; buftype[aaa]!='\0'; aaa++)
											{
												type[bufseg][aab]=buftype[aaa];
												++aab;
											}
											type[bufseg][aab]='\0';
******/





											len[bufseg]=buflen;
										}
                                            					 fsetpos(fin, &pos1);
									}
								}
							}
						}
/****** printf ******/
						for(aaa=0; name[aaa]!='\0'; aaa++)
						{
							printf("%c", name[aaa]);
						}
						printf(","); fflush(stdout);
						for(aaa=0; aaa<=8; aaa++)
						{
							if(isalpha(acc[aaa][0]))
							{
								for(aab=0; acc[aaa][aab]!='\0'; aab++)
								{
									printf("%c", acc[aaa][aab]); fflush(stdout);
								}
							}
							printf(","); fflush(stdout);






/******
							if(isalpha(type[aaa][0]))
							{
								for(aab=0; type[aaa][aab]!='\0'; aab++)
								{
									printf("%c", type[aaa][aab]); fflush(stdout);
								}
							}
							printf(","); fflush(stdout);
******/






							printf("%d", len[aaa]); fflush(stdout);
							printf(","); fflush(stdout);
/******/
                                                        printf("%d", seg[aaa]); fflush(stdout);
							printf(","); fflush(stdout);

                                                        totalseg=totalseg+seg[aaa];
/******/
						}
						printf("\n");
/****** printf ******/
						goto owari1;
					}
				}
			}
		}
		owari1: ;
		fclose(fin);
	}
/******/
        printf("%d\n", totalseg); fflush(stdout);
/******/
}
