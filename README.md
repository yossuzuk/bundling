# Source code for "Detecting natural selection by parsimony method without inferring ancestral sequences in hemagglutinin of influenza A virus A(H1N1)pdm09"

## Overview

This repository contains C source code used in the study "Detecting natural selection by parsimony method without inferring ancestral sequences in hemagglutinin of influenza A virus A(H1N1)pdm09".

## Directory structure

src/     C source files

## Source files

classifiavacc.1.c : classifying sequences according to strain and isolate names

classifiavblastx.1.c : classifying iav sequences into segments

coevo.ug-x.1gr.bat3.nogap.bound.1.c : identifying co-evolving pairs of complementary nucleotide sequence regions within non-conventional iavs

coevo.ug-x.1gr.nonbat4486.nogap.bound.1.c : identifying co-evolving pairs of complementary nucleotide sequence regions within conventional iavs

coevo.ug-x.2gr.bet.4486.3.bound.1.c : identifying co-evolving pairs of complementary nucleotide sequence regions between conventional and non-conventional iavs

combsegseqcsv.1.c : combining sequencies all segments

elimnotallsegcsv.1.c : eliminating iav without sequences for all segments

elimredunseqstraincomb.1.c : eliminating iav having the same entire genomic sequence with another iav

elimseqfasstrangenuc.1.c : eliminating sequences with ambiguous nucleotides

elimseqfasterminal.1.c : eliminating sequences without specified terminal sequences

extentsource.2or.c : extracting entries with specified words in source organism fiels

extentver.nomemory.1.c : extracting entries with specified versions

extentver.nomemory.fas.1.c : extracting entries with specified versions in fasta file

extseq.1.c : extracting sequences from entries

extseq.str.iso.1.c : extracting sequences with strain and isolate names from entries

extverlen.1.c : extracting versions of entries containing specified or greater number of nucleotide sites

## Compilation

gcc classifiavacc.1.c -lm -o classifiavacc.1

gcc classifiavblastx.1.c -lm -o classifiavblastx.1

gcc coevo.ug-x.1gr.bat3.nogap.bound.1.c -lm -o coevo.ug-x.1gr.bat3.nogap.bound.1

gcc coevo.ug-x.1gr.nonbat4486.nogap.bound.1.c -lm -o coevo.ug-x.1gr.nonbat4486.nogap.bound.1

gcc coevo.ug-x.2gr.bet.4486.3.bound.1.c -lm -o coevo.ug-x.2gr.bet.4486.3.bound.1

gcc combsegseqcsv.1.c -lm -o combsegseqcsv.1

gcc elimnotallsegcsv.1.c -lm -o elimnotallsegcsv.1

gcc elimredunseqstraincomb.1.c -lm -o elimredunseqstraincomb.1

gcc elimseqfasstrangenuc.1.c -lm -o elimseqfasstrangenuc.1

gcc elimseqfasterminal.1.c -lm -o elimseqfasterminal.1

gcc extentsource.2or.c -lm -o extentsource.2or

gcc extentver.nomemory.1.c -lm -o extentver.nomemory.1

gcc extentver.nomemory.fas.1.c -lm -o extentver.nomemory.fas.1

gcc extseq.1.c -lm -o extseq.1

gcc extverlen.1.c -lm -o extverlen.1

gcc extseq.str.iso.1.c -lm -o extseq.str.iso.1

## Example

classifiavacc.1 iav.800.nostr.str.iso.seg.agc.act.seq > iav.800.classifiavacc.23791.csv

classifiavblastx.1 iav.800.nostr.str.iso.seq > iav.800.nostr.str.iso.seg.1456379.seq

coevo.ug-x.1gr.bat3.nogap.bound.1 pb2.4489.w pb1.4489.w pa.4489.w ha.4489.w np.4489.w na.4489.w m.4489.w ns.4489.w 1 1 0.0 > coevo.ug-x.1gr.bat3.nogap.bound.1.1.0.0

coevo.ug-x.1gr.nonbat4486.nogap.bound.1 pb2.4489.w pb1.4489.w pa.4489.w ha.4489.w np.4489.w na.4489.w m.4489.w ns.4489.w 1 1 0.0 > coevo.ug-x.1gr.nonbat4486.nogap.bound.1.1.0.0

coevo.ug-x.2gr.bet.4486.3.bound.1 pb2.4489.w pb1.4489.w pa.4489.w ha.4489.w np.4489.w na.4489.w m.4489.w ns.4489.w 1 1 0.0 4486 4486.0 3.0 > coevo.ug-x.2gr.bet.4486.3.bound.1.1.0.0

combsegseqcsv.1 iav.800.nostr.str.iso.seg.agc.act.allseg.7509.seq iav.800.classifiavacc.allseg.csv 5 8 11 14 17 20 23 26 > iav.800.nostr.str.iso.seg.agc.act.allseg.7509.comb.seq

elimnotallsegcsv.1 iav.800.classifiavacc.23791.csv > iav.800.classifiavacc.allseg.csv

elimredunseqstraincomb.1 iav.800.nostr.str.iso.seg.agc.act.allseg.7509.comb.seq iav.800.classifiavacc.allseg.csv 5 8 11 14 17 20 23 26 > iav.800.classifiavacc.allseg.comb.noredun.csv

elimseqfasstrangenuc.1 iav.800.seq 0.0 > iav.800.nostr.seq

elimseqfasterminal.1 iav.800.nostr.str.iso.seg.1456379.seq agc act > iav.800.nostr.str.iso.seg.agc.act.seq

extentsource.2or alphainfluenzavirus influenzaavirus ddbj142.dat > iav.dat

extentver.nomemory.1 iav.dat iav.len.800 > iav.800.dat

extentver.nomemory.fas.1 iav.800.dat iav.800.nostr.seq > iav.800.nostr.dat

extseq.1 iav.800.dat > iav.800.seq

extverlen.1 iav.dat 800 > iav.len.800

extseq.str.iso.1 iav.800.nostr.dat > iav.800.nostr.str.iso.seq

## Data

The input and output datasets used in this study are available on Zenodo: 

DOI: https://doi.org/10.5281/zenodo.20932236


## Contact

Yoshiyuki Suzuki

Nagoya City University

yossuzuk@nsc.nagoya-cu.ac.jp
