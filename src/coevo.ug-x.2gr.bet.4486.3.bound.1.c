#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#define MAXNAME 50
#define MAXSEQ 2500
#define MAXENT 4500
#define MAXBUF 1000

int main(int argc, char *argv[])
{
	struct entries {char name[MAXNAME]; char seq[MAXSEQ];};
	struct entries entry1[MAXENT];
	struct entries entry2[MAXENT];
	struct entries buf;
	FILE *fin;
	char buffer[MAXBUF];
	int aaa, aab, aac, aad;
	int aa; /* Variable for buffer[sequence] */
	int ac, downcut, output;
	int sites;
	int n; /* Variable for comparison. */
	int s; /* Variable for entry number. */
	int bn, bs; /* Variable for buffer structure. */
	int compare;
	int p, q; /* variable for print */
	int length;
	double comple; /* complementarity */
	double nocomp; /* non-complementarity */
	double coevolpair;
	char ua, ug, cg, au, gc, gu;
	char ua1, ug1, cg1, au1, gc1, gu1;
	char ua2, ug2, cg2, au2, gc2, gu2;
	char aviflag;
	int seqnum1, sitnum1;
	int seqnum2, sitnum2;
	int baa, bab;
	int zaa;
	int complem;
	int thresh1, thresh2;
	double thresh3;
	int thresh4;
	int match;
	int gupair, augcpair;
	int difference;
	double total, complement;
        double utoa, utog;
        double ctog;
        double atou;
        double gtou, gtoc;
        double gaps;
	double complecount;
	double coevol0, coevol1, coevol2, coevol3, coevol4, coevol5, coevol6, coevol7, coevol8, coevol9, coevol10, coevol11;
	double coevol12, coevol13, coevol14, coevol15, coevol16, coevol17, coevol18, coevol19, coevol20;
	double uanum1, ugnum1, cgnum1, aunum1, gcnum1, gunum1;
	double uanum2, ugnum2, cgnum2, aunum2, gcnum2, gunum2;

	double bound1, bound2;

	int numgroup1;

/****** Error message for command ******/
	if(argc!=15)
	{
		printf("coevo.x : a program to scan coevolving complementary sites within genome\n"); fflush(stdout);
		printf("use     : coevosapo.x alnfile1 alnfile2 alnfile3 alnfile4 alnfile5 alnfile6 alnfile7 alnfile8 windowsize matchsize deleteriousseqprop numgroup1int numgroup1double numgroup2double\n"); fflush(stdout);
		printf("example : coevo.x     seg.1.w  seg.2.w  seg.3.w  seg.4.w  seg.5.w  seg.6.w  seg.7.w  seg.8.w  20         18        0.1                4486         4486.0          3.0\n"); fflush(stdout);
		exit(1);
	}

	thresh1=atoi(argv[9]);
	thresh2=atoi(argv[10]);
	thresh3=atof(argv[11]);
/******/
	thresh4=atoi(argv[12]);
/******/

	bound1=ceil(thresh3*(atof(argv[13])));
	bound2=ceil(thresh3*(atof(argv[14])));

printf("%d %d %f\n", thresh1, thresh2, thresh3); fflush(stdout);



	complecount=0.0;
	coevol0=0.0;
	coevol1=0.0;
	coevol2=0.0;
	coevol3=0.0;
	coevol4=0.0;
	coevol5=0.0;
	coevol6=0.0;
	coevol7=0.0;
	coevol8=0.0;
	coevol9=0.0;
	coevol10=0.0;
	coevol11=0.0;
	coevol12=0.0;
	coevol13=0.0;
	coevol14=0.0;
	coevol15=0.0;
	coevol16=0.0;
	coevol17=0.0;
	coevol18=0.0;
	coevol19=0.0;
	coevol20=0.0;



/******/
        for(baa=1; baa<=8; baa++)
        {
                for(bab=baa; bab<=8; bab++)
                {
/******/



/****** getting sequences from alignment 1 ******/
	s=0;
	if((fin=fopen(argv[baa], "r"))==NULL) /****** getting sequences from alignment 1 ******/
	{
		printf("No file.\n"); fflush(stdout);
		exit(1);
	}
	for(ac=0; ac<MAXENT; ac++)
	{
		entry1[ac].name[0]='\0';
		entry1[ac].seq[0]='\0';
	}
	while(fgets(buffer, MAXBUF, fin)!=NULL)
	{
		if(!isspace(buffer[0]) && buffer[0]!='/') /****** if the line is not intermediate or end ******/
		{
			for(aa=0; !isspace(buffer[aa]); aa++)
			{
				buf.name[aa]=buffer[aa];
			}
			buf.name[aa]='\0';
			for(aa; isspace(buffer[aa]); aa++) { ; } /****** skipping the space ******/
			bs=0; /****** gaps are included ******/
			for(aa; buffer[aa]!='\n'; aa++)
			{
				if(!isspace(buffer[aa]))
				{
					buf.seq[bs]=buffer[aa];
					++bs;
				}
			}
			buf.seq[bs]='\0';
			compare=0;
			for(n=0; n<s; n++)
			{
				if(strcmp(entry1[n].name, buf.name)==0)
				{
					strcat(entry1[n].seq, buf.seq);
					compare=1;
				}
			}
			if(compare==0)
			{
				strcpy(entry1[s].name, buf.name);
				strcpy(entry1[s].seq, buf.seq);
				++s;
			}
		}
	}
	fclose(fin);
	seqnum1=s; /****** seqnum1 is the number of sequences in alignment 1 ******/
	for(aaa=0; entry1[0].seq[aaa]!='\0'; aaa++)
	{
		;
	}
	sitnum1=aaa; /****** sitnum1 is the number of sites including gaps in alignment 1 ******/

/******/
printf("%s : #seq = %d\t#site = %d      ", argv[baa], seqnum1, sitnum1); fflush(stdout);
/******/

/****** getting sequences from alignment 2 ******/
	s=0;
	if((fin=fopen(argv[bab], "r"))==NULL) /****** getting sequences from alignment 2 ******/
	{
		printf("No file.\n"); fflush(stdout);
		exit(1);
	}
	for(ac=0; ac<MAXENT; ac++)
	{
		entry2[ac].name[0]='\0';
		entry2[ac].seq[0]='\0';
	}
	while(fgets(buffer, MAXBUF, fin)!=NULL) /* Get string into buffer. */
	{
		if(!isspace(buffer[0]) && buffer[0]!='/') /* if the line is not the intermediate or the end */
		{
			for(aa=0; !isspace(buffer[aa]); aa++)
			{
				buf.name[aa]=buffer[aa];
			}
			buf.name[aa]='\0';
			for(aa; isspace(buffer[aa]); aa++) { ; } /* skipping the space */
			bs=0; /****** gaps are included ******/
			for(aa; buffer[aa]!='\n'; aa++)
			{
				if(!isspace(buffer[aa]))
				{ buf.seq[bs]=buffer[aa]; ++bs; }
			}
			buf.seq[bs]='\0';
			compare=0;
			for(n=0; n<s; n++)
			{
				if(strcmp(entry2[n].name, buf.name)==0)
				{ strcat(entry2[n].seq, buf.seq); compare=1; }
			}
			if(compare==0)
			{ strcpy(entry2[s].name, buf.name); strcpy(entry2[s].seq, buf.seq); ++s; }
		}
	}
	fclose(fin);
	seqnum2=s; /* seqnum2 is the number of sequences in alignment 2 */
	for(aaa=0; entry2[0].seq[aaa]!='\0'; aaa++)
	{
		;
	}
	sitnum2=aaa; /****** sitnum2 is the number of sites including gaps in alignment 2 ******/

/******/
printf("%s : #seq = %d\t#site = %d\n", argv[bab], seqnum2, sitnum2); fflush(stdout);
/******/







	if(baa!=bab) /****** different segment ******/
	{

        for(aaa=0; aaa<=sitnum1-thresh1; aaa++)
        {
        	for(aab=sitnum2-1; thresh1-1<=aab; aab--)
        	{




			for(zaa=0; zaa<thresh1; zaa++) /****** complementarity ******/
			{
				comple=0.0;
				nocomp=0.0;
				for(aac=0; aac<thresh4; aac++) /****** for group1 sequences ******/
				{

					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		             	   	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))

					|| ((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			       	       	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ comple=comple+1.0; }
					else
					{ nocomp=nocomp+1.0; }

				}
				if(nocomp>bound1) /****** noncomplementary sites equal to or smaller than the kiriage value ******/
				{
					goto owari1;
				}

				comple=0.0;
				nocomp=0.0;
				for(aac=thresh4; aac<seqnum1; aac++) /****** for group2 sequences ******/
				{
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		             	   	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))

					|| ((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			       	       	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ comple=comple+1.0; }
					else
					{ nocomp=nocomp+1.0; }
				}
				if(nocomp>bound2) /****** noncomplementary sites equal to or smaller than the kiriage value ******/
				{
					goto owari1;
				}
			}

			coevolpair=0.0;

			for(zaa=0; zaa<thresh1; zaa++) /* coevolution */
			{
				ua1='N'; uanum1=0.0;
				ug1='N'; ugnum1=0.0;
				cg1='N'; cgnum1=0.0;
				au1='N'; aunum1=0.0;
				gu1='N'; gunum1=0.0;
				gc1='N'; gcnum1=0.0;
				for(aac=0; aac<thresh4; aac++) /****** for group1 sequences ******/
				{


					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		        	    	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a')))
					{ ua1='Y'; uanum1=uanum1+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ ug1='Y'; ugnum1=ugnum1+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ cg1='Y'; cgnum1=cgnum1+1.0; }
					if(((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ au1='Y'; aunum1=aunum1+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ gu1='Y'; gunum1=gunum1+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		      	            	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ gc1='Y'; gcnum1=gcnum1+1.0; }

				}

				ua2='N'; uanum2=0.0;
				ug2='N'; ugnum2=0.0;
				cg2='N'; cgnum2=0.0;
				au2='N'; aunum2=0.0;
				gu2='N'; gunum2=0.0;
				gc2='N'; gcnum2=0.0;
				for(aac=thresh4; aac<seqnum1; aac++) /****** for group2 sequences ******/
				{
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		        	    	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a')))
					{ ua2='Y'; uanum2=uanum2+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ ug2='Y'; ugnum2=ugnum2+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ cg2='Y'; cgnum2=cgnum2+1.0; }
					if(((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ au2='Y'; aunum2=aunum2+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ gu2='Y'; gunum2=gunum2+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		      	            	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ gc2='Y'; gcnum2=gcnum2+1.0; }
				}

/****** completely unshared ******/
				if(((ua1=='Y') && (ua2=='Y'))
/******                         || ((ug1=='Y') && (ug2=='Y')) ******/
				|| ((cg1=='Y') && (cg2=='Y'))
				|| ((au1=='Y') && (au2=='Y'))
/******                         || ((gu1=='Y') && (gu2=='Y')) ******/
				|| ((gc1=='Y') && (gc2=='Y')))
				{
					goto owari2;
				}
/******
ua
ug
cg
au
gu
gc
******/
/******
				if(((ua1=='Y') && (cg2=='Y'))
				|| ((ua1=='Y') && (au2=='Y'))
******                         || ((ua1=='Y') && (gu2=='Y')) ******
				|| ((ua1=='Y') && (gc2=='Y'))

******				|| ((ug1=='Y') && (au2=='Y')) ******
******				|| ((ug1=='Y') && (gu2=='Y')) ******
******				|| ((ug1=='Y') && (gc2=='Y')) ******

				|| ((cg1=='Y') && (ua2=='Y'))
				|| ((cg1=='Y') && (au2=='Y'))
******				|| ((cg1=='Y') && (gu2=='Y')) ******
				|| ((cg1=='Y') && (gc2=='Y'))

				|| ((au1=='Y') && (ua2=='Y'))
******				|| ((au1=='Y') && (ug2=='Y')) ******
				|| ((au1=='Y') && (cg2=='Y'))
				|| ((au1=='Y') && (gc2=='Y'))

				|| ((gu1=='Y') && (ua2=='Y'))
******				|| ((gu1=='Y') && (ug2=='Y')) ******
				|| ((gu1=='Y') && (cg2=='Y'))

				|| ((gc1=='Y') && (ua2=='Y'))
******				|| ((gc1=='Y') && (ug2=='Y')) ******
				|| ((gc1=='Y') && (cg2=='Y'))
				|| ((gc1=='Y') && (au2=='Y')))
******/






				if(((uanum1>bound1) && (cgnum2>bound2))
				|| ((uanum1>bound1) && (aunum2>bound2))
/******                         || ((uanum1>bound1) && (gunum2>bound2)) ******/
				|| ((uanum1>bound1) && (gcnum2>bound2))

/******				|| ((ugnum1>bound1) && (aunum2>bound2)) ******/
/******				|| ((ugnum1>bound1) && (gunum2>bound2)) ******/
/******				|| ((ugnum1>bound1) && (gcnum2>bound2)) ******/

				|| ((cgnum1>bound1) && (uanum2>bound2))
				|| ((cgnum1>bound1) && (aunum2>bound2))
/******				|| ((cgnum1>bound1) && (gunum2>bound2)) ******/
				|| ((cgnum1>bound1) && (gcnum2>bound2))

				|| ((aunum1>bound1) && (uanum2>bound2))
/******				|| ((aunum1>bound1) && (ugnum2>bound2)) ******/
				|| ((aunum1>bound1) && (cgnum2>bound2))
				|| ((aunum1>bound1) && (gcnum2>bound2))

				|| ((gunum1>bound1) && (uanum2>bound2))
/******				|| ((gunum1>bound1) && (ugnum2>bound2)) ******/
				|| ((gunum1>bound1) && (cgnum2>bound2))

				|| ((gcnum1>bound1) && (uanum2>bound2))
/******				|| ((gcnum1>bound1) && (ugnum2>bound2)) ******/
				|| ((gcnum1>bound1) && (cgnum2>bound2))
				|| ((gcnum1>bound1) && (aunum2>bound2)))
				{
					coevolpair=coevolpair+1.0;
				}

				owari2: ;

			}

			printf("%d", aaa+1); fflush(stdout);
			printf("   "); fflush(stdout);
			for(zaa=0; zaa<thresh1; zaa++)
			{
				printf("%c", entry1[0].seq[aaa+zaa]); fflush(stdout);
			}
			printf("   "); fflush(stdout);
			printf("%d", aab+1); fflush(stdout);
			printf("   "); fflush(stdout);
			for(zaa=0; zaa<thresh1; zaa++)
			{
				printf("%c", entry2[0].seq[aab-zaa]); fflush(stdout);
			}
			printf("   "); fflush(stdout);
			printf("%d   %f\n", thresh1, coevolpair); fflush(stdout);

			complecount=complecount+1.0;
					
			if(coevolpair==0.0) { coevol0=coevol0+1.0; }
			if(coevolpair==1.0) { coevol1=coevol1+1.0; }
			if(coevolpair==2.0) { coevol2=coevol2+1.0; }
			if(coevolpair==3.0) { coevol3=coevol3+1.0; }
			if(coevolpair==4.0) { coevol4=coevol4+1.0; }
			if(coevolpair==5.0) { coevol5=coevol5+1.0; }
			if(coevolpair==6.0) { coevol6=coevol6+1.0; }
			if(coevolpair==7.0) { coevol7=coevol7+1.0; }
			if(coevolpair==8.0) { coevol8=coevol8+1.0; }
			if(coevolpair==9.0) { coevol9=coevol9+1.0; }
			if(coevolpair==10.0) { coevol10=coevol10+1.0; }
			if(coevolpair==11.0) { coevol11=coevol11+1.0; }
			if(coevolpair==12.0) { coevol12=coevol12+1.0; }
			if(coevolpair==13.0) { coevol13=coevol13+1.0; }
			if(coevolpair==14.0) { coevol14=coevol14+1.0; }
			if(coevolpair==15.0) { coevol15=coevol15+1.0; }
			if(coevolpair==16.0) { coevol16=coevol16+1.0; }
			if(coevolpair==17.0) { coevol17=coevol17+1.0; }
			if(coevolpair==18.0) { coevol18=coevol18+1.0; }
			if(coevolpair==19.0) { coevol19=coevol19+1.0; }
			if(coevolpair==20.0) { coevol20=coevol20+1.0; }
			owari1: ;

		}
	}

	} /****** different segment ******/


















	if(baa==bab) /****** same segment ******/
	{

	for(aaa=thresh1; aaa<=sitnum1-thresh1; aaa++)
	{
		for(aab=aaa-1; thresh1-1<=aab; aab--)
		{






			for(zaa=0; zaa<thresh1; zaa++) /* complementarity */
			{
				comple=0.0;
				nocomp=0.0;
				for(aac=0; aac<thresh4; aac++) /****** for group1 sequences ******/
				{

					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		             	   	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))

					|| ((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			       	       	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ comple=comple+1.0; }
					else
					{ nocomp=nocomp+1.0; }

				}
				if(nocomp>bound1) /****** noncomplementary sites equal to or smaller than the kiriage value ******/
				{
					goto owari6;
				}

				comple=0.0;
				nocomp=0.0;
				for(aac=thresh4; aac<seqnum1; aac++) /****** for group2 sequences ******/
				{
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		             	   	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
			               	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g'))

					|| ((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
/******
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			               	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u'))
******/
					|| ((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
			       	       	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ comple=comple+1.0; }
					else
					{ nocomp=nocomp+1.0; }
				}
				if(nocomp>bound2) /****** noncomplementary sites equal to or smaller than the kiriage value ******/
				{
					goto owari6;
				}
			}

			coevolpair=0.0;

			for(zaa=0; zaa<thresh1; zaa++) /* coevolution */
			{

				ua1='N'; uanum1=0.0;
				ug1='N'; ugnum1=0.0;
				cg1='N'; cgnum1=0.0;
				au1='N'; aunum1=0.0;
				gu1='N'; gunum1=0.0;
				gc1='N'; gcnum1=0.0;
				for(aac=0; aac<thresh4; aac++) /****** for group1 sequences ******/
				{

					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		        	    	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a')))
					{ ua1='Y'; uanum1=uanum1+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ ug1='Y'; ugnum1=ugnum1+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ cg1='Y'; cgnum1=cgnum1+1.0; }
					if(((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ au1='Y'; aunum1=aunum1+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ gu1='Y'; gunum1=gunum1+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		      	            	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ gc1='Y'; gcnum1=gcnum1+1.0; }

				}

				ua2='N'; uanum2=0.0;
				ug2='N'; ugnum2=0.0;
				cg2='N'; cgnum2=0.0;
				au2='N'; aunum2=0.0;
				gu2='N'; gunum2=0.0;
				gc2='N'; gcnum2=0.0;
				for(aac=thresh4; aac<seqnum1; aac++)
				{
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		        	    	 && (entry2[aac].seq[aab-zaa]=='A' || entry2[aac].seq[aab-zaa]=='a')))
					{ ua2='Y'; uanum2=uanum2+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='T' || entry1[aac].seq[aaa+zaa]=='t' || entry1[aac].seq[aaa+zaa]=='U' || entry1[aac].seq[aaa+zaa]=='u')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ ug2='Y'; ugnum2=ugnum2+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='C' || entry1[aac].seq[aaa+zaa]=='c')
		              	    	 && (entry2[aac].seq[aab-zaa]=='G' || entry2[aac].seq[aab-zaa]=='g')))
					{ cg2='Y'; cgnum2=cgnum2+1.0; }
					if(((entry1[aac].seq[aaa+zaa]=='A' || entry1[aac].seq[aaa+zaa]=='a')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ au2='Y'; aunum2=aunum2+1.0; }
/******
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		              	    	 && (entry2[aac].seq[aab-zaa]=='T' || entry2[aac].seq[aab-zaa]=='t' || entry2[aac].seq[aab-zaa]=='U' || entry2[aac].seq[aab-zaa]=='u')))
					{ gu2='Y'; gunum2=gunum2+1.0; }
******/
					if(((entry1[aac].seq[aaa+zaa]=='G' || entry1[aac].seq[aaa+zaa]=='g')
		      	            	 && (entry2[aac].seq[aab-zaa]=='C' || entry2[aac].seq[aab-zaa]=='c')))
					{ gc2='Y'; gcnum2=gcnum2+1.0; }
				}

/****** completely unshared ******/
				if(((ua1=='Y') && (ua2=='Y'))
/******				|| ((ug1=='Y') && (ug2=='Y')) ******/
				|| ((cg1=='Y') && (cg2=='Y'))
				|| ((au1=='Y') && (au2=='Y'))
/******				|| ((gu1=='Y') && (gu2=='Y')) ******/
				|| ((gc1=='Y') && (gc2=='Y')))
				{
					goto owari7;
				}



/******
				if(((ua1=='Y') && (cg2=='Y'))
				|| ((ua1=='Y') && (au2=='Y'))
******                          || ((ua1=='Y') && (gu2=='Y')) ******
				|| ((ua1=='Y') && (gc2=='Y'))

******				|| ((ug1=='Y') && (au2=='Y')) ******
******				|| ((ug1=='Y') && (gu2=='Y')) ******
******				|| ((ug1=='Y') && (gc2=='Y')) ******

				|| ((cg1=='Y') && (ua2=='Y'))
				|| ((cg1=='Y') && (au2=='Y'))
******				|| ((cg1=='Y') && (gu2=='Y')) ******
				|| ((cg1=='Y') && (gc2=='Y'))

				|| ((au1=='Y') && (ua2=='Y'))
******				|| ((au1=='Y') && (ug2=='Y')) ******
				|| ((au1=='Y') && (cg2=='Y'))
				|| ((au1=='Y') && (gc2=='Y'))

				|| ((gu1=='Y') && (ua2=='Y'))
******				|| ((gu1=='Y') && (ug2=='Y')) ******
				|| ((gu1=='Y') && (cg2=='Y'))

				|| ((gc1=='Y') && (ua2=='Y'))
******				|| ((gc1=='Y') && (ug2=='Y')) ******
				|| ((gc1=='Y') && (cg2=='Y'))
				|| ((gc1=='Y') && (au2=='Y')))
******/



				if(((uanum1>bound1) && (cgnum2>bound2))
				|| ((uanum1>bound1) && (aunum2>bound2))
/******                         || ((uanum1>bound1) && (gunum2>bound2)) ******/
				|| ((uanum1>bound1) && (gcnum2>bound2))

/******				|| ((ugnum1>bound1) && (aunum2>bound2)) ******/
/******				|| ((ugnum1>bound1) && (gunum2>bound2)) ******/
/******				|| ((ugnum1>bound1) && (gcnum2>bound2)) ******/

				|| ((cgnum1>bound1) && (uanum2>bound2))
				|| ((cgnum1>bound1) && (aunum2>bound2))
/******				|| ((cgnum1>bound1) && (gunum2>bound2)) ******/
				|| ((cgnum1>bound1) && (gcnum2>bound2))

				|| ((aunum1>bound1) && (uanum2>bound2))
/******				|| ((aunum1>bound1) && (ugnum2>bound2)) ******/
				|| ((aunum1>bound1) && (cgnum2>bound2))
				|| ((aunum1>bound1) && (gcnum2>bound2))

				|| ((gunum1>bound1) && (uanum2>bound2))
/******				|| ((gunum1>bound1) && (ugnum2>bound2)) ******/
				|| ((gunum1>bound1) && (cgnum2>bound2))

				|| ((gcnum1>bound1) && (uanum2>bound2))
/******				|| ((gcnum1>bound1) && (ugnum2>bound2)) ******/
				|| ((gcnum1>bound1) && (cgnum2>bound2))
				|| ((gcnum1>bound1) && (aunum2>bound2)))
				{
					coevolpair=coevolpair+1.0;
				}


				owari7: ;

			}

			printf("%d", aaa+1); fflush(stdout);
			printf("   "); fflush(stdout);
			for(zaa=0; zaa<thresh1; zaa++)
			{
				printf("%c", entry1[0].seq[aaa+zaa]); fflush(stdout);
			}
			printf("   "); fflush(stdout);
			printf("%d", aab+1); fflush(stdout);
			printf("   "); fflush(stdout);
			for(zaa=0; zaa<thresh1; zaa++)
			{
				printf("%c", entry2[0].seq[aab-zaa]); fflush(stdout);
			}
			printf("   "); fflush(stdout);
			printf("%d   %f\n", thresh1, coevolpair); fflush(stdout);

			complecount=complecount+1.0;
					
			if(coevolpair==0.0) { coevol0=coevol0+1.0; }
			if(coevolpair==1.0) { coevol1=coevol1+1.0; }
			if(coevolpair==2.0) { coevol2=coevol2+1.0; }
			if(coevolpair==3.0) { coevol3=coevol3+1.0; }
			if(coevolpair==4.0) { coevol4=coevol4+1.0; }
			if(coevolpair==5.0) { coevol5=coevol5+1.0; }
			if(coevolpair==6.0) { coevol6=coevol6+1.0; }
			if(coevolpair==7.0) { coevol7=coevol7+1.0; }
			if(coevolpair==8.0) { coevol8=coevol8+1.0; }
			if(coevolpair==9.0) { coevol9=coevol9+1.0; }
			if(coevolpair==10.0) { coevol10=coevol10+1.0; }
			if(coevolpair==11.0) { coevol11=coevol11+1.0; }
			if(coevolpair==12.0) { coevol12=coevol12+1.0; }
			if(coevolpair==13.0) { coevol13=coevol13+1.0; }
			if(coevolpair==14.0) { coevol14=coevol14+1.0; }
			if(coevolpair==15.0) { coevol15=coevol15+1.0; }
			if(coevolpair==16.0) { coevol16=coevol16+1.0; }
			if(coevolpair==17.0) { coevol17=coevol17+1.0; }
			if(coevolpair==18.0) { coevol18=coevol18+1.0; }
			if(coevolpair==19.0) { coevol19=coevol19+1.0; }
			if(coevolpair==20.0) { coevol20=coevol20+1.0; }

			owari6: ;

		}
	}

	} /****** same segment ******/








/******/
		}
	}
/******/



	printf("%f\n", complecount); fflush(stdout);
	printf("coevol site pair  0   %f\n", coevol0); fflush(stdout);
	printf("coevol site pair  1   %f\n", coevol1); fflush(stdout);
	printf("coevol site pair  2   %f\n", coevol2); fflush(stdout);
	printf("coevol site pair  3   %f\n", coevol3); fflush(stdout);
	printf("coevol site pair  4   %f\n", coevol4); fflush(stdout);
	printf("coevol site pair  5   %f\n", coevol5); fflush(stdout);
	printf("coevol site pair  6   %f\n", coevol6); fflush(stdout);
	printf("coevol site pair  7   %f\n", coevol7); fflush(stdout);
	printf("coevol site pair  8   %f\n", coevol8); fflush(stdout);
	printf("coevol site pair  9   %f\n", coevol9); fflush(stdout);
	printf("coevol site pair 10   %f\n", coevol10); fflush(stdout);
	printf("coevol site pair 11   %f\n", coevol11); fflush(stdout);
	printf("coevol site pair 12   %f\n", coevol12); fflush(stdout);
	printf("coevol site pair 13   %f\n", coevol13); fflush(stdout);
	printf("coevol site pair 14   %f\n", coevol14); fflush(stdout);
	printf("coevol site pair 15   %f\n", coevol15); fflush(stdout);
	printf("coevol site pair 16   %f\n", coevol16); fflush(stdout);
	printf("coevol site pair 17   %f\n", coevol17); fflush(stdout);
	printf("coevol site pair 18   %f\n", coevol18); fflush(stdout);
	printf("coevol site pair 19   %f\n", coevol19); fflush(stdout);
	printf("coevol site pair 20   %f\n", coevol20); fflush(stdout);
}
